/*
 * Amiga for Retro-Go.
 *
 * Retro-Go glue around the platform-independent Amiga core from
 * rlucencic/esp32ami (components/amiga).
 */
#include <rg_system.h>
#include <amiga.h>

#if defined(RG_INPUT_USB_GAMEPAD)
#include <rg_usb_hid.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define OUTPUT_WIDTH  320
#define OUTPUT_HEIGHT 240
#define AUDIO_CHUNK   512

/* The Amiga PAL picture is 720x568 (284 beam lines, each doubled). The
 * standard 256-line display sits 15 lines into that window; it is scaled
 * down to 240 lines. The 720 hires pixels are halved to 360 lores pixels
 * and centre-cropped to 320.
 */
#define SRC_TOP_LINE   15
#define SRC_LINES      256
#define SRC_CROP_X     40

static rg_app_t *app;
static rg_surface_t *surface;
static amiga_config_t machine;
static uint8_t *kickstart_image;
static uint32_t kickstart_size;
static char kickstart_path[RG_PATH_MAX + 1];
static uint8_t *extension_image;
static bool initialized;
static char g_scan_dir[RG_PATH_MAX + 1];
static bool disk_pick_requested;
static bool keyboard_requested;
static uint32_t last_buttons;
static uint8_t pending_key;
static int pending_key_frames;

#if defined(RG_INPUT_USB_GAMEPAD)
static bool hid_menu_requested;
#endif

static const char *SETTING_MODEL = "model";

static const char *const model_names[] = {
    "A500", "A2000", "A600", "A1200", NULL
};

static void *psram_alloc(size_t size)
{
    void *ptr = heap_caps_malloc(size, MALLOC_CAP_SPIRAM);
    if (!ptr)
        ptr = heap_caps_malloc(size, MALLOC_CAP_8BIT);
    return ptr;
}

static bool file_exists(const char *path)
{
    return rg_storage_exists(path);
}

static bool load_valid_kickstart(const char *path)
{
    void *data = NULL;
    size_t size = 0;
    int major = 0, minor = 0;

    if (!rg_storage_read_file(path, &data, &size, 0) || !data || !size)
        return false;

    if (!amiga_kickstart_version((const uint8_t *)data, (uint32_t)size, &major, &minor)) {
        free(data);
        return false;
    }

    free(kickstart_image);
    kickstart_image = data;
    kickstart_size = (uint32_t)size;
    snprintf(kickstart_path, sizeof(kickstart_path), "%s", path);
    RG_LOGI("Kickstart %d.%d from %s (%u bytes)", major, minor, path,
            (unsigned)kickstart_size);
    return true;
}

typedef struct {
    char path[2 * RG_PATH_MAX + 1];
    int score;
} rom_candidate_t;

static int rom_scan_cb(const rg_scandir_t *file, void *arg)
{
    rom_candidate_t *best = arg;
    const char *name = file->basename;

    if (!file->is_file || !name)
        return RG_SCANDIR_CONTINUE;
    if (!rg_extension_match(name, "rom bin"))
        return RG_SCANDIR_CONTINUE;
    if (strstr(name, "-ext") || strstr(name, "ext.rom"))
        return RG_SCANDIR_CONTINUE;

    int score = 0;
    if (strstr(name, "kickstart")) score += 4;
    if (strstr(name, "kick13")) score += 4;
    if (strstr(name, "amiga-os-130")) score += 5;
    if (strstr(name, "amiga-os")) score += 3;
    if (strstr(name, "aros")) score += 2;
    if (!score)
        return RG_SCANDIR_CONTINUE;

    if (score > best->score) {
        snprintf(best->path, sizeof(best->path), "%s/%s", g_scan_dir, name);
        best->score = score;
    }
    return RG_SCANDIR_CONTINUE;
}

static bool find_kickstart_in(const char *dir)
{
    static const char *const candidates[] = {
        "kickstart.rom", "kick13.rom", "kickstart13.rom",
        "amiga-os-120.rom", "amiga-os-130.rom", "amiga-os-204.rom",
        "amiga-os-205-a600.rom", "amiga-os-300-a1200.rom",
        "amiga-os-310-a600.rom", "amiga-os-310-a1200.rom",
        "aros.rom", "aros-20250422.rom", NULL
    };
    char path[RG_PATH_MAX + 1];

    for (int i = 0; candidates[i]; i++) {
        snprintf(path, sizeof(path), "%s/%s", dir, candidates[i]);
        if (file_exists(path) && load_valid_kickstart(path))
            return true;
    }

    rom_candidate_t best = {0};
    snprintf(g_scan_dir, sizeof(g_scan_dir), "%s", dir);
    rg_storage_scandir(dir, rom_scan_cb, &best, RG_SCANDIR_FILES);
    if (best.path[0] && load_valid_kickstart(best.path))
        return true;

    return false;
}

static bool find_kickstart(void)
{
    if (find_kickstart_in(RG_BASE_PATH_BIOS))
        return true;

    char dir[RG_PATH_MAX + 1];
    if (app && app->romPath) {
        snprintf(dir, sizeof(dir), "%s", rg_dirname(app->romPath));
        if (find_kickstart_in(dir))
            return true;
    } else {
        snprintf(dir, sizeof(dir), "%s", RG_BASE_PATH_ROMS "/amiga");
        if (find_kickstart_in(dir))
            return true;
    }

    return false;
}

/* AROS needs its extension ROM ($E00000-$E7FFFF). Derive it from the
 * Kickstart's name when present; other Kickstarts do not use one.
 */
static bool find_extension(const char *kickstart_path)
{
    char path[RG_PATH_MAX + 1];
    const char *dot = strrchr(kickstart_path, '.');

    if (!dot || !strstr(kickstart_path, "aros"))
        return false;

    snprintf(path, sizeof(path), "%.*s-ext.rom", (int)(dot - kickstart_path), kickstart_path);
    if (!file_exists(path)) {
        snprintf(path, sizeof(path), "%s/aros-20250422-ext.rom", RG_BASE_PATH_BIOS);
        if (!file_exists(path))
            return false;
    }

    void *data = NULL;
    size_t size = 0;
    if (!rg_storage_read_file(path, &data, &size, 0) || size != 512 * 1024) {
        free(data);
        RG_LOGW("AROS extension ROM unusable: %s", path);
        return false;
    }
    extension_image = data;
    RG_LOGI("AROS extension ROM from %s", path);
    return true;
}

static void apply_model(int model)
{
    if (model < AMIGA_A500) model = AMIGA_A500;
    if (model > AMIGA_A1200) model = AMIGA_A1200;

    machine.model = (amiga_model_t)model;
    machine.ntsc = false;
    machine.ecs = false;
    machine.chip_size = 512 * 1024;
    machine.slow_size = 512 * 1024;
    machine.fast_size = 0;

    switch (machine.model) {
    case AMIGA_A2000:
        machine.slow_size = 0;
        machine.fast_size = 1024 * 1024;
        break;
    case AMIGA_A600:
        machine.ecs = true;
        machine.chip_size = 1024 * 1024;
        machine.slow_size = 0;
        break;
    case AMIGA_A1200:
        machine.ecs = true;
        machine.chip_size = 2048 * 1024;
        machine.slow_size = 0;
        break;
    default:
        break;
    }
}

static bool machine_start(void)
{
    if (!find_kickstart()) {
        rg_gui_alert("Amiga", "No Kickstart or AROS ROM found in\n" RG_BASE_PATH_BIOS);
        return false;
    }

    find_extension(kickstart_path);

    memset(&machine, 0, sizeof(machine));
    apply_model(rg_settings_get_number(NS_APP, SETTING_MODEL, AMIGA_A500));

    machine.chip = psram_alloc(machine.chip_size);
    machine.slow = machine.slow_size ? psram_alloc(machine.slow_size) : NULL;
    machine.fast = machine.fast_size ? psram_alloc(machine.fast_size) : NULL;
    machine.rom = psram_alloc(kickstart_size);
    machine.kickstart = kickstart_image;
    machine.kickstart_size = kickstart_size;
    machine.extension = extension_image;
    machine.ext_rom = extension_image ? psram_alloc(512 * 1024) : NULL;
    machine.picture = psram_alloc(amiga_picture_size());

    if (!machine.chip || (machine.slow_size && !machine.slow) ||
        (machine.fast_size && !machine.fast) || !machine.rom || !machine.picture ||
        (extension_image && !machine.ext_rom)) {
        rg_gui_alert("Amiga", "Not enough memory to start the Amiga.");
        return false;
    }

    if (!amiga_init(&machine)) {
        rg_gui_alert("Amiga", "The Kickstart/AROS ROM was rejected.");
        return false;
    }

    initialized = true;
    return true;
}

static void machine_stop(void)
{
    if (initialized) {
        amiga_floppy_flush();
        initialized = false;
    }
    free(machine.chip);
    free(machine.slow);
    free(machine.fast);
    free(machine.rom);
    free(machine.ext_rom);
    free(machine.picture);
    memset(&machine, 0, sizeof(machine));
    free(kickstart_image);
    kickstart_image = NULL;
    free(extension_image);
    extension_image = NULL;
}

static void render_surface(void)
{
    uint16_t line[1440];

    amiga_screen_signature();

    const int width = amiga_screen_width();
    const int step = width >= 1440 ? 4 : 2;
    const int crop = SRC_CROP_X * (step / 2);

    for (int y = 0; y < OUTPUT_HEIGHT; y++) {
        const int src_row = SRC_TOP_LINE + (y * SRC_LINES) / OUTPUT_HEIGHT;
        uint16_t *dst = (uint16_t *)((uint8_t *)surface->data + y * surface->stride);

        amiga_render_line_rgb565(src_row * 2, line);
        const uint16_t *src = line + crop;
        int x_limit = width > crop ? (width - 1 - crop) / step + 1 : 0;
        if (x_limit > OUTPUT_WIDTH) {
            x_limit = OUTPUT_WIDTH;
        }
        for (int x = 0; x < x_limit; x++) {
            dst[x] = *src;
            src += step;
        }
        for (int x = x_limit; x < OUTPUT_WIDTH; x++) {
            dst[x] = 0;
        }
    }
}

static void audio_drain(void)
{
    int16_t buffer[AUDIO_CHUNK * 2];
    int frames;

    while ((frames = amiga_audio_render(buffer, AUDIO_CHUNK)) > 0)
        rg_audio_submit((const rg_audio_frame_t *)buffer, (size_t)frames);
}

static void audio_discard(void)
{
    int16_t buffer[AUDIO_CHUNK * 2];
    while (amiga_audio_render(buffer, AUDIO_CHUNK) > 0)
        ;
}

static const rg_keyboard_layout_t amiga_keyboard = {
    .layout = "1234567890"
              "qwertyuiop"
              "asdfghjkl;"
              "zxcvbnm,./"
              "-=[]'\\`   "
              "FFFFFFFFFF",
    .columns = 10,
    .rows = 6,
    .label = "Amiga",
};

/* Shift layer: same physical keys, shifted meaning (uppercase/symbols).
 * amiga_type() applies Shift for such characters, so plain text delivery
 * typed from either layer produces the right Amiga key events. */
static const rg_keyboard_layout_t amiga_keyboard_shift = {
    .layout = "!@#$%^&*()"
              "QWERTYUIOP"
              "ASDFGHJKL:"
              "ZXCVBNM<>?"
              "_+{}|\"~   "
              "FFFFFFFFFF",
    .columns = 10,
    .rows = 6,
    .label = "Amiga",
};

static void deliver_typed_text(const char *text)
{
    amiga_type(text);
    for (int i = 0; i < 2000 && amiga_typing(); i++) {
        amiga_run_frame();
        audio_discard();
    }
    for (int i = 0; i < 2; i++) {
        amiga_run_frame();
        audio_discard();
    }

    /* Render into the surface only: the keyboard session draws its overlay
     * into the same surface and submits once, so the keyboard does not
     * flash off-screen between the Amiga update and the overlay redraw. */
    while (rg_display_is_busy())
        rg_task_yield();
    render_surface();
}

/* Momentary raw keycode press (for the F1-F10 row, which amiga_type()
 * cannot reach: those keys have no ASCII character). */
static void deliver_keycode(uint8_t code)
{
    amiga_key(code, true);
    for (int i = 0; i < 2; i++) {
        amiga_run_frame();
        audio_discard();
    }
    amiga_key(code, false);
    for (int i = 0; i < 2; i++) {
        amiga_run_frame();
        audio_discard();
    }

    while (rg_display_is_busy())
        rg_task_yield();
    render_surface();
}

static void draw_keyboard_submit(const rg_keyboard_layout_t *layout, int cursor)
{
    while (rg_display_is_busy())
        rg_task_yield();
    rg_gui_draw_virtual_keyboard(RG_GUI_CENTER, RG_GUI_BOTTOM,
                                 layout, cursor, false);
    rg_display_submit(surface, 0);
}

static void virtual_keyboard_session(void)
{
    const rg_keyboard_layout_t *layout = &amiga_keyboard;
    const int count = (int)(layout->columns * layout->rows);
    int cursor = 0;

    rg_audio_set_mute(true);

    /* Composite the keyboard into the Amiga surface in RAM and submit once
     * per change. Without rg_gui_set_surface() every gui draw primitive
     * goes over SPI individually, which is slow and repaints the keyboard
     * key by key (visible flicker). Only redraw when something changed:
     * the old loop repainted the full keyboard on every 1 s wait timeout. */
    rg_gui_set_surface(surface);
    draw_keyboard_submit(layout, cursor);

    /* Drain the press that opened the keyboard (hold-START / menu entry). */
    rg_input_wait_for_key(RG_KEY_ALL, false, 500);

    while (true) {
        const uint32_t buttons = rg_input_read_gamepad();
        int next = cursor;
        bool dirty = false;

        if (buttons & RG_KEY_B)
            break;
        if (buttons & RG_KEY_Y) {
            layout = (layout == &amiga_keyboard) ? &amiga_keyboard_shift
                                                 : &amiga_keyboard;
            dirty = true;
        } else if (buttons & RG_KEY_X) {
            const char backspace[2] = {8, 0}; /* DEL char over amiga_type() */
            deliver_typed_text(backspace);
            dirty = true;
        } else if (buttons & RG_KEY_A) {
            const int f_row = (int)((layout->rows - 1) * layout->columns);
            if (cursor >= f_row) {
                /* Bottom row: ten F cells, left to right = F1..F10 */
                deliver_keycode((uint8_t)(0x50 + (cursor - f_row)));
            } else {
                char text[2] = {layout->layout[cursor], 0};
                deliver_typed_text(text);
            }
            dirty = true;
        } else if (buttons & RG_KEY_START) {
            deliver_typed_text("\n");
            dirty = true;
        } else if (buttons & RG_KEY_SELECT) {
            deliver_typed_text(" ");
            dirty = true;
        } else {
            if (buttons & RG_KEY_LEFT) --next;
            else if (buttons & RG_KEY_RIGHT) ++next;
            else if (buttons & RG_KEY_UP) next -= (int)layout->columns;
            else if (buttons & RG_KEY_DOWN) next += (int)layout->columns;

            if (next >= 0 && next < count && next != cursor) {
                cursor = next;
                dirty = true;
            }
        }

        if (dirty)
            draw_keyboard_submit(layout, cursor);

        /* One action per press: wait for release, then for the next press.
         * Waiting only for release (the old loop) made quick taps vanish
         * (released before the read) and held keys step once per timeout. */
        rg_input_wait_for_key(RG_KEY_ALL, false, 500);
        rg_input_wait_for_key(RG_KEY_ANY, true, 500);
        if (!dirty)
            rg_system_tick(0);
    }

    rg_gui_set_surface(NULL);
    while (rg_display_is_busy())
        rg_task_yield();
    render_surface();
    rg_display_submit(surface, 0);

    audio_discard();
    rg_audio_set_mute(false);
    rg_input_wait_for_key(RG_KEY_ALL, false, 1000);
}

static bool load_state_handler(const char *filename)
{
    RG_LOGW("Save states are not supported yet: %s", filename);
    return false;
}

static bool save_state_handler(const char *filename)
{
    RG_LOGW("Save states are not supported yet: %s", filename);
    return false;
}

/* Log true exceptions (not interrupts, trace only a few times) to the
 * serial console: the Guru Meditation screen is Kickstart's alert after
 * one, and its vector + PC is what a bug report needs. Bus/address/
 * illegal errors (2/3/4, and the double-bus-fault halt reported as 2)
 * are the ones that guru, so they get a generous cap (200); the caps
 * only stop a looping fault from flooding the console */
static void exception_log(unsigned int vector)
{
    static uint16_t seen[16];
    static const uint16_t limit[16] = {
        0, 0, 200, 200, 200, 50, 50, 50, 50, 5, 50, 50, 50, 50, 50, 50
    };

    if (vector == 0 || vector >= 16)
        return;
    if (seen[vector]++ >= limit[vector])
        return;
    amiga_status_t st;
    amiga_get_status(&st);
    RG_LOGW("exception %u PC %06lx SR %04x frame %lu", vector,
            (unsigned long)st.pc & 0xFFFFFF, st.sr, (unsigned long)st.frames);
}

static bool reset_handler(bool hard)
{
    if (!initialized)
        return false;
    amiga_reset();
    return true;
}

static bool screenshot_handler(const char *filename, int width, int height)
{
    if (!surface)
        return false;
    while (rg_display_is_busy())
        rg_task_yield();
    return rg_surface_save_image_file(surface, filename, width, height);
}

static void event_handler(int event, void *arg)
{
    if (event == RG_EVENT_REDRAW) {
        if (surface)
            rg_display_submit(surface, 0);
    } else if (event == RG_EVENT_SHUTDOWN) {
        rg_audio_set_mute(true);
        machine_stop();
    }
}

static rg_gui_event_t model_update_cb(rg_gui_option_t *option, rg_gui_event_t event)
{
    int model = rg_settings_get_number(NS_APP, SETTING_MODEL, AMIGA_A500);

    if (event == RG_DIALOG_PREV || event == RG_DIALOG_NEXT) {
        model += (event == RG_DIALOG_NEXT) ? 1 : -1;
        if (model < AMIGA_A500) model = AMIGA_A1200;
        if (model > AMIGA_A1200) model = AMIGA_A500;
        rg_settings_set_number(NS_APP, SETTING_MODEL, model);
    }
    if (model < AMIGA_A500) model = AMIGA_A500;
    if (model > AMIGA_A1200) model = AMIGA_A1200;
    snprintf(option->value, 32, "%s", model_names[model]);
    return RG_DIALOG_VOID;
}

static rg_gui_event_t disk_update_cb(rg_gui_option_t *option, rg_gui_event_t event)
{
    if (event == RG_DIALOG_ENTER)
        disk_pick_requested = true;

    const char *path = amiga_floppy_path(0);
    snprintf(option->value, 32, "%s", path ? rg_basename(path) : "(empty)");
    return RG_DIALOG_VOID;
}

static rg_gui_event_t eject_update_cb(rg_gui_option_t *option, rg_gui_event_t event)
{
    if (event == RG_DIALOG_ENTER)
        amiga_floppy_eject(0);
    snprintf(option->value, 32, "%s", amiga_floppy_path(0) ? "Inserted" : "(empty)");
    return RG_DIALOG_VOID;
}

static rg_gui_event_t keyboard_update_cb(rg_gui_option_t *option, rg_gui_event_t event)
{
    if (event == RG_DIALOG_ENTER)
        keyboard_requested = true;
    snprintf(option->value, 32, "%s", "Hold START");
    return RG_DIALOG_VOID;
}

static void options_handler(rg_gui_option_t *dest)
{
    *dest++ = (rg_gui_option_t){0, "Model (restart)", "-",
                                RG_DIALOG_FLAG_NORMAL, &model_update_cb};
    *dest++ = (rg_gui_option_t){0, "Disk 1", "-",
                                RG_DIALOG_FLAG_NORMAL, &disk_update_cb};
    *dest++ = (rg_gui_option_t){0, "Eject disk", "-",
                                RG_DIALOG_FLAG_NORMAL, &eject_update_cb};
    *dest++ = (rg_gui_option_t){0, "Virtual keyboard", "-",
                                RG_DIALOG_FLAG_NORMAL, &keyboard_update_cb};
    *dest = (rg_gui_option_t)RG_DIALOG_END;
}

static bool disk_validator(const char *path)
{
    return rg_extension_match(path, "adf rp9");
}

/* Fast disk picker: the shared rg_gui_file_picker dialog redraws over SPI
 * primitive by primitive and loses taps during the blocking redraw. This
 * picker composites the dialog into the Amiga surface in RAM (like the
 * virtual keyboard) and submits once per change, with press-edge polling. */
#define DISK_PICKER_MAX 256

typedef struct {
    char (*names)[256];
    int count;
} disk_list_t;

static int disk_picker_cb(const rg_scandir_t *file, void *arg)
{
    disk_list_t *list = arg;
    if (!file->is_file || list->count >= DISK_PICKER_MAX)
        return RG_SCANDIR_CONTINUE;
    if (!disk_validator(file->path))
        return RG_SCANDIR_CONTINUE;
    snprintf(list->names[list->count], 256, "%s", file->basename);
    list->count++;
    return RG_SCANDIR_CONTINUE;
}

/* Manual list rendering, O(visible rows) per redraw. rg_gui_draw_dialog
 * re-measures every option's text on each draw (hundreds of glyph scans
 * for a full disc folder), which made each navigation step slow. */
static void draw_disk_picker_submit(const disk_list_t *list, int sel)
{
    const int visible = 10;
    const int pitch = 18;
    const int box_x = 6;
    const int box_w = OUTPUT_WIDTH - 12;
    const int box_h = 24 + visible * pitch + 6;
    const int box_y = (OUTPUT_HEIGHT - box_h) / 2;
    const int top = (sel / visible) * visible;

    while (rg_display_is_busy())
        rg_task_yield();
    rg_gui_draw_rect(box_x, box_y, box_w, box_h, 2, C_WHITE, C_BLACK);
    rg_gui_draw_text(box_x, box_y + 4, box_w, "Insert disk", C_WHITE, C_BLACK, RG_TEXT_ALIGN_CENTER);
    for (int row = 0; row < visible; row++) {
        const int i = top + row;
        if (i >= list->count)
            break;
        const int y = box_y + 24 + row * pitch;
        const bool selected = (i == sel);
        rg_gui_draw_rect(box_x + 4, y, box_w - 8, pitch - 2, 0, 0,
                         selected ? C_WHITE : C_BLACK);
        rg_gui_draw_text(box_x + 8, y + 1, box_w - 16, list->names[i],
                         selected ? C_BLACK : C_WHITE,
                         selected ? C_WHITE : C_BLACK, 0);
    }
    rg_display_submit(surface, 0);
}

static void disk_picker(void)
{
    char start_path[RG_PATH_MAX + 1];
    const char *current = amiga_floppy_path(0);

    if (current) {
        snprintf(start_path, sizeof(start_path), "%s", rg_dirname(current));
    } else if (app->romPath) {
        snprintf(start_path, sizeof(start_path), "%s", rg_dirname(app->romPath));
    } else {
        snprintf(start_path, sizeof(start_path), "%s", RG_BASE_PATH_ROMS);
    }

    disk_list_t list = {0};
    list.names = calloc(DISK_PICKER_MAX, 256);
    if (!list.names || !rg_storage_scandir(start_path, disk_picker_cb, &list, 0) || list.count < 1) {
        rg_gui_alert("Insert disk", "Folder is empty.");
        free(list.names);
        return;
    }

    /* Open on the inserted disk when it is in this folder's list. */
    int sel = 0;
    if (current) {
        const char *current_name = rg_basename(current);
        for (int i = 0; i < list.count; i++) {
            if (strcasecmp(list.names[i], current_name) == 0) {
                sel = i;
                break;
            }
        }
    }

    rg_gui_set_surface(surface);
    rg_gui_draw_status_bars();
    draw_disk_picker_submit(&list, sel);

    /* Drain the press that opened the picker (hold-SELECT / menu entry). */
    rg_input_wait_for_key(RG_KEY_ALL, false, 500);

    int selected = -1;
    uint32_t prev_buttons = 0;
    uint32_t held_dir = 0;
    int64_t dir_since_us = 0, last_step_us = 0;
    while (true) {
        const uint32_t buttons = rg_input_read_gamepad();
        const uint32_t pressed = buttons & ~prev_buttons;
        const int64_t now = rg_system_timer();
        bool dirty = false;
        prev_buttons = buttons;

        if (pressed & RG_KEY_B) {
            break;
        } else if (pressed & RG_KEY_A) {
            selected = sel;
            break;
        }

        /* Directions: step on press, then repeat after 350 ms at ~11/s.
         * LEFT/RIGHT page by 10 so long disc lists scroll quickly. */
        uint32_t dir = 0;
        int delta = 0;
        if (buttons & RG_KEY_UP)           { dir = RG_KEY_UP;    delta = -1;  }
        else if (buttons & RG_KEY_DOWN)    { dir = RG_KEY_DOWN;  delta = 1;   }
        else if (buttons & RG_KEY_LEFT)    { dir = RG_KEY_LEFT;  delta = -10; }
        else if (buttons & RG_KEY_RIGHT)   { dir = RG_KEY_RIGHT; delta = 10;  }

        if (dir != held_dir) {
            held_dir = dir;
            dir_since_us = now;
            if (dir) {
                sel = (sel + delta) % list.count;
                if (sel < 0) sel += list.count;
                last_step_us = now;
                dirty = true;
            }
        } else if (dir && now - dir_since_us >= 350000 && now - last_step_us >= 90000) {
            sel = (sel + delta) % list.count;
            if (sel < 0) sel += list.count;
            last_step_us = now;
            dirty = true;
        }

        if (dirty)
            draw_disk_picker_submit(&list, sel);

        rg_task_delay(10);
        rg_system_tick(0);
    }

    rg_input_wait_for_key(RG_KEY_ALL, false, 500);
    rg_gui_set_surface(NULL);
    while (rg_display_is_busy())
        rg_task_yield();
    render_surface();
    rg_display_submit(surface, 0);

    if (selected >= 0) {
        char path[RG_PATH_MAX + 1];
        int n = snprintf(path, sizeof(path), "%s/%s", start_path, list.names[selected]);
        bool ok = n >= 0 && n < (int)sizeof(path) && amiga_floppy_insert(0, path);
        if (!ok)
            rg_gui_alert("Amiga", "Unable to insert this floppy image.");
    }

    free(list.names);
}

static void queue_key(uint8_t code)
{
    pending_key = code;
    pending_key_frames = 4;
}

static uint8_t gamepad_to_joystick(uint32_t buttons)
{
    uint8_t joystick = 0;

    if (buttons & RG_KEY_UP)    joystick |= AMIGA_JOY_UP;
    if (buttons & RG_KEY_DOWN)  joystick |= AMIGA_JOY_DOWN;
    if (buttons & RG_KEY_LEFT)  joystick |= AMIGA_JOY_LEFT;
    if (buttons & RG_KEY_RIGHT) joystick |= AMIGA_JOY_RIGHT;
    if (buttons & (RG_KEY_A | RG_KEY_B)) joystick |= AMIGA_JOY_FIRE;
    if (buttons & (RG_KEY_X | RG_KEY_Y)) joystick |= AMIGA_JOY_FIRE2;

    return joystick;
}

#if defined(RG_INPUT_USB_GAMEPAD)
static uint8_t hid_usage_to_amiga(uint8_t usage)
{
    static const uint8_t ascii_map[] = {
        0x20, 0x35, 0x33, 0x22, 0x12, 0x23, 0x24, 0x25, 0x17, 0x26, 0x27, 0x28,
        0x37, 0x36, 0x18, 0x19, 0x10, 0x13, 0x21, 0x14, 0x16, 0x34, 0x11, 0x32,
        0x15, 0x31,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        0x44, 0x45, 0x41, 0x42, 0x40, 0x0B, 0x0C, 0x1A, 0x1B, 0x0D,
        0x2B, 0x29, 0x2A, 0x00, 0x38, 0x39, 0x3A,
    };
    static const uint8_t modifier_map[] = {
        0x63, 0x60, 0x64, 0x66, 0x63, 0x61, 0x65, 0x67,
    };
    static const uint8_t keypad_map[] = {
        0x1D, 0x1E, 0x1F, 0x2D, 0x2E, 0x2F, 0x3D, 0x3E, 0x3F, 0x0F, 0x3C,
    };

    if (usage >= 0x04 && usage <= 0x38)
        return ascii_map[usage - 0x04];
    if (usage >= 0x3A && usage <= 0x43)
        return (uint8_t)(0x50 + (usage - 0x3A)); /* F1..F10 */
    if (usage >= 0x59 && usage <= 0x63)
        return keypad_map[usage - 0x59];
    if (usage >= 0xE0 && usage <= 0xE7)
        return modifier_map[usage - 0xE0];

    switch (usage) {
    case 0x39: return 0x62; /* Caps Lock */
    case 0x4C: return 0x46; /* Delete */
    case 0x4F: return 0x4E; /* Right */
    case 0x50: return 0x4F; /* Left */
    case 0x51: return 0x4D; /* Down */
    case 0x52: return 0x4C; /* Up */
    case 0x54: return 0x5C; /* Keypad / */
    case 0x55: return 0x5D; /* Keypad * */
    case 0x56: return 0x4A; /* Keypad - */
    case 0x57: return 0x5E; /* Keypad + */
    case 0x58: return 0x43; /* Keypad Enter */
    case 0x64: return 0x30; /* ISO extra key */
    case 0x75: return 0x5F; /* Help */
    default:   return 0xFF;
    }
}

static void poll_usb_keyboard(void)
{
    uint8_t usage;
    bool pressed;

    while (rg_usb_hid_get_key_event(&usage, &pressed)) {
        if (usage == 0x45) { /* F12 */
            if (pressed)
                hid_menu_requested = true;
            continue;
        }
        uint8_t code = hid_usage_to_amiga(usage);
        if (code != 0xFF)
            amiga_key(code, pressed);
    }
}
#endif

static bool insert_content(const char *path)
{
    if (!path || !path[0])
        return true;

    if (rg_extension_match(path, "adf rp9")) {
        if (!amiga_floppy_insert(0, path)) {
            rg_gui_alert("Amiga", "Unable to insert this floppy image.");
            return false;
        }
        return true;
    }

    if (rg_extension_match(path, "hdf")) {
        if (!amiga_hd_insert(0, path)) {
            rg_gui_alert("Amiga", "Unable to insert this hard disk image.");
            return false;
        }
        return true;
    }

    rg_gui_alert("Amiga", "Unsupported content. Use ADF, RP9 or HDF.");
    return false;
}

void app_main(void)
{
    const rg_config_t system_config = {
        .sampleRate = AMIGA_AUDIO_HZ,
        .frameRate = 50,
        .storageRequired = true,
        .romRequired = true,
        .isLauncher = false,
        .handlers = {
            .loadState = &load_state_handler,
            .saveState = &save_state_handler,
            .reset = &reset_handler,
            .screenshot = &screenshot_handler,
            .event = &event_handler,
            .options = &options_handler,
        },
        .mallocAlwaysInternal = 0,
    };

    app = rg_system_init(&system_config);
    app->frameskip = 0;
    amiga_exception_hook = exception_log;

#if defined(RG_INPUT_USB_GAMEPAD)
    rg_usb_hid_set_keyboard_gamepad(false);
#endif

    if (!rg_settings_exists(NS_APP, "DispScaling"))
        rg_display_set_scaling(RG_DISPLAY_SCALING_FULL);

    surface = rg_surface_create(OUTPUT_WIDTH, OUTPUT_HEIGHT, RG_PIXEL_565_LE, MEM_FAST);
    if (!surface) {
        rg_gui_alert("Amiga", "Unable to allocate the output surface.");
        rg_system_exit();
        return;
    }

    if (!machine_start()) {
        rg_system_exit();
        return;
    }

    if (!insert_content(app->romPath)) {
        rg_system_exit();
        return;
    }

    amiga_audio_enable(true);

    unsigned skip_frames = 0;
    int64_t start_pressed_us = 0;
    bool start_chord_seen = false;
    int64_t select_pressed_us = 0;
    bool select_chord_seen = false;
    while (true) {
        const int64_t started_us = rg_system_timer();
        const uint32_t buttons = rg_input_read_gamepad();
        const uint32_t buttons2 = rg_input_read_gamepad2();

        const uint32_t pressed = buttons & ~last_buttons;
        last_buttons = buttons;

#if defined(RG_INPUT_USB_GAMEPAD)
        poll_usb_keyboard();
        const bool menu_requested = hid_menu_requested;
        hid_menu_requested = false;
#else
        const bool menu_requested = false;
#endif

        if ((buttons & (RG_KEY_MENU | RG_KEY_OPTION)) || menu_requested) {
            rg_audio_set_mute(true);
            if ((buttons & RG_KEY_MENU) || menu_requested)
                rg_gui_game_menu();
            else
                rg_gui_options_menu();
            rg_audio_set_mute(false);
            if (disk_pick_requested) {
                disk_pick_requested = false;
                disk_picker();
            }
            if (keyboard_requested) {
                keyboard_requested = false;
                virtual_keyboard_session();
            }
            /* Cancel pending short-press keys: START/SELECT may have been
             * held to form the MENU/OPTION chord that opened this menu. */
            start_pressed_us = 0;
            start_chord_seen = false;
            select_pressed_us = 0;
            select_chord_seen = false;
            last_buttons = rg_input_read_gamepad();
            while (rg_input_read_gamepad() & (RG_KEY_MENU | RG_KEY_OPTION))
                rg_task_delay(20);
#if defined(RG_INPUT_USB_GAMEPAD)
            rg_usb_hid_flush_key_events();
#endif
            continue;
        }

        /* Hold START ~700 ms to open the virtual keyboard (frodo-style).
         * START+SELECT cannot be used: targets without a MENU button map
         * that chord to MENU in rg_input before the app sees it. A short
         * START press sends Return on release instead. */
        if (buttons & RG_KEY_START) {
            if (start_pressed_us == 0)
                start_pressed_us = started_us;
            if (buttons & ~RG_KEY_START)
                start_chord_seen = true;
            if (!start_chord_seen && started_us - start_pressed_us >= 700000) {
                if (pending_key_frames > 0) {
                    amiga_key(pending_key, false);
                    pending_key_frames = 0;
                }
                virtual_keyboard_session();
                start_pressed_us = 0;
                start_chord_seen = false;
                last_buttons = rg_input_read_gamepad();
#if defined(RG_INPUT_USB_GAMEPAD)
                rg_usb_hid_flush_key_events();
#endif
                continue;
            }
        } else if (start_pressed_us != 0) {
            if (!start_chord_seen)
                queue_key(0x44); /* Return */
            start_pressed_us = 0;
            start_chord_seen = false;
        }

        /* Hold SELECT ~700 ms to open the disk picker (change disk without
         * going through the options menu). A short SELECT press sends
         * Space on release instead. */
        if (buttons & RG_KEY_SELECT) {
            if (select_pressed_us == 0)
                select_pressed_us = started_us;
            if (buttons & ~RG_KEY_SELECT)
                select_chord_seen = true;
            if (!select_chord_seen && started_us - select_pressed_us >= 700000) {
                if (pending_key_frames > 0) {
                    amiga_key(pending_key, false);
                    pending_key_frames = 0;
                }
                disk_picker();
                select_pressed_us = 0;
                select_chord_seen = false;
                while (rg_input_read_gamepad() & RG_KEY_SELECT)
                    rg_task_delay(20);
                last_buttons = rg_input_read_gamepad();
#if defined(RG_INPUT_USB_GAMEPAD)
                rg_usb_hid_flush_key_events();
#endif
                continue;
            }
        } else if (select_pressed_us != 0) {
            if (!select_chord_seen)
                queue_key(0x40); /* Space */
            select_pressed_us = 0;
            select_chord_seen = false;
        }

        if (pending_key_frames > 0) {
            if (pending_key_frames == 4)
                amiga_key(pending_key, true);
            if (--pending_key_frames == 0)
                amiga_key(pending_key, false);
        }

        /* A second gamepad is player 2's joystick on Amiga port 1; the
         * mouse (also port 1) then steps aside. */
#if defined(RG_INPUT_USB_GAMEPAD)
        const bool port1_joystick = rg_usb_hid_gamepad_connected(1);
#else
        const bool port1_joystick = false;
#endif
        amiga_port1_joystick(port1_joystick);
        amiga_joystick(gamepad_to_joystick(buttons));
        amiga_joystick2(port1_joystick ? gamepad_to_joystick(buttons2) : 0);

        int mouse_dx = 0;
        int mouse_dy = 0;
        uint8_t mouse_buttons = 0;
        bool usb_mouse = false;
#if defined(RG_INPUT_USB_GAMEPAD)
        /* Always drain the mouse so movement made while port 1 is a joystick
         * does not make the pointer jump when it is unplugged. */
        usb_mouse = rg_usb_hid_read_mouse(&mouse_dx, &mouse_dy, &mouse_buttons);
#endif
        if (port1_joystick) {
            mouse_dx = 0;
            mouse_dy = 0;
            mouse_buttons = 0;
        } else if (!usb_mouse) {
            if (buttons & RG_KEY_UP)    mouse_dy -= 1;
            if (buttons & RG_KEY_DOWN)  mouse_dy += 1;
            if (buttons & RG_KEY_LEFT)  mouse_dx -= 1;
            if (buttons & RG_KEY_RIGHT) mouse_dx += 1;
            if (buttons & RG_KEY_L)     mouse_buttons |= 0x01; /* left mouse button */
            if (buttons & RG_KEY_R)     mouse_buttons |= 0x02; /* right mouse button */
        }
        amiga_mouse(mouse_dx, mouse_dy, mouse_buttons);

        const bool display_busy = rg_display_is_busy();
        const bool render_video = skip_frames == 0 && !display_busy;

        amiga_run_frame();

        int busy_us = (int)(rg_system_timer() - started_us);

        if (render_video) {
            const int64_t render_started_us = rg_system_timer();
            render_surface();
            busy_us += (int)(rg_system_timer() - render_started_us);
            rg_display_submit(surface, 0);
        }

        rg_system_tick(busy_us);
        audio_drain();

        if (skip_frames > 0)
            skip_frames--;
        else if (app->frameskip > 0)
            skip_frames = app->frameskip;
    }
}
