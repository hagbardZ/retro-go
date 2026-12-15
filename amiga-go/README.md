# Amiga Go (`amiga-go`)

Amiga emulator port for Retro-Go, based on the platform-independent core of
[rlucencic/esp32ami](https://github.com/rlucencic/esp32ami) (MIT).

## Screenshots

<img src="1.jpg" width="400" alt="Amiga Go - 1">
<img src="2.jpg" width="400" alt="Amiga Go - 2">
<img src="3.jpg" width="400" alt="Amiga Go - 3">
<img src="4.jpg" width="400" alt="Amiga Go - 4">

## Sources

- Core: `components/amiga/` (vendored into this project as `amiga-go/components/amiga/`)
  - `amiga.c`, `display.c`, `audio.c`, `floppy.c`, `input.c`, `mem.c`, ...
  - Public API in `components/amiga/include/amiga.h`.
- CPU core: `components/musashi/` (vendored from the evansm7 fork in
  `esp32emu`), with generated opcode tables.
- Debugger: intentionally **not** included (lean port; no `emudbg`/lwip).

## Building

Use ESP-IDF **v5.5.4** (as documented for the Martendo32 targets).

```bash
source ~/.espressif/v5.3.5/esp-idf/export.sh
python rg_tool.py --target martendo32-ips-hdmi --no-networking build amiga-go
python rg_tool.py --target martendo32-ips-hdmi --no-networking build-img launcher amiga-go
python rg_tool.py --target martendo32-ips-hdmi --no-networking flash amiga-go
```

The full image with launcher + amiga-go is written to
`retro-go_bootstrapped-26-g73f52-dirty_martendo32-ips-hdmi.img`.

## Configuration

- Kickstart/AROS ROMs are looked for in `/sd/retro-go/bios/` (then the content
  directory as a fallback).
- Models: A500, A2000, A600, A1200 (option; restart required after change).
- Content: ADF/RP9 floppy images inserted via the app options, or by holding
  SELECT for 700 ms (change-disk picker shortcut). In the picker, UP/DOWN
  navigate (hold to repeat), LEFT/RIGHT page by 10, A inserts, B cancels.

## Controls

- Joystick: Retro-Go gamepad -> Amiga joystick (port 2), fire via A/B, second
  fire via X/Y.
- Second joystick (Martendo32, a second USB gamepad): player 2's joystick on
  Amiga port 1, fire via A/B, second fire via X/Y. While a second gamepad is
  connected, port 1 is a joystick and the emulated mouse is unavailable;
  unplug it to get the mouse back.
- Mouse: emulated from the gamepad — d-pad directions move the Amiga mouse
  (port 1); L/R shoulders are the left/right mouse buttons. The same d-pad
  directions also feed the Amiga joystick, so joystick and mouse based games
  both get movement.
- USB mouse (Martendo32, USB OTG host): a USB HID mouse drives the Amiga mouse
  on port 1 with relative motion and the left/right/middle buttons. It is
  unavailable while a second gamepad occupies port 1.
- Keyboard-ish keys: short START -> Return, short SELECT -> Space (sent on
  release); hold START 700 ms -> virtual keyboard, hold SELECT 700 ms ->
  change-disk picker.
- USB keyboard (Martendo32 USB OTG host): typing is forwarded to the emulated
  Amiga as native key events, so Workbench and keyboard-driven software work.
  F1-F10, the cursor keys, Caps Lock, Delete, Help and the numeric keypad are
  mapped to their Amiga counterparts. F12 opens the Retro-Go game menu (the
  keyboard does not double as a gamepad in amiga-go).
- Onscreen keyboard: see the next section (no USB keyboard needed).

### Onscreen keyboard

When no USB keyboard is attached, amiga-go provides an onscreen keyboard
(similar to frodo's virtual C64 keyboard). It works regardless of whether a
USB keyboard is connected; a connected USB keyboard always types directly.

Open it by **holding START for about 700 ms** (like frodo; START+SELECT
cannot be used because Martendo32 maps that chord to MENU), or via
**Options -> Virtual keyboard**. While it is open:

| Handheld control | Action |
|---|---|
| D-pad | Move the cursor |
| A | Type the highlighted character / send the highlighted F-key |
| Y | Toggle the Shift layer (uppercase letters and symbols) |
| X | Backspace (DEL) |
| START | Return (inside the keyboard) |
| SELECT | Space |
| B | Close the keyboard |

The keyboard stays open after each character and remembers the cursor
position during the session, so words and repeated letters are easy to enter.
It has six rows:

- Digits, QWERTY letters, and `;` / `,` / `.` / `/` punctuation.
- A symbol row with `- = [ ] \ ' \`` (plus spaces).
- The same keys shifted (`!@#$%^&*()`, uppercase, `:` / `"` / `< > ?`, `_+{}|\"~`)
  on the Shift layer toggled with Y.
- A bottom row of ten **F** cells: left to right these send **F1-F10**.

Outside the onscreen keyboard, a short START press sends Return and a short
SELECT press sends Space (both on release); holding START opens this
keyboard and holding SELECT opens the change-disk picker. Ctrl, the Amiga
keys, Help, the cursor keys and the numeric keypad are only available on a
connected USB keyboard.

## Audio

- The Amiga core outputs stereo; on the Martendo32 (single speaker) `RG_AUDIO_MONO_OUT`
  mixes it to mono so both channels are audible.

## Known limitations

- No save states.
- PAL only for now (NTSC not implemented in this port yet).
- Output is a 320x240 downscale of the Amiga picture (720x568 hires PAL -> 320x240).
- Audio: 44100 Hz stereo Paula output.

## Performance

Measured on the Martendo32 IPS-HDMI while playing Shadow of the Beast III
(system stats while playing):

- FPS: 42-62 (busy: 77-99%)
- PAL target: 50 Hz

## Status

First working build; Kickstart loading screen and a game (Nebulus) booted fine.

## Thanks

Thanks to Robert Lucencic and the [esp32ami](https://github.com/rlucencic/esp32ami)
team for the platform-independent Amiga core, and to the
[esp32emu](https://github.com/rlucencic/esp32emu) team for the Musashi 68000 core.

## Vendored sources / provenance

- Core: `esp32ami` @ `6f37fbead8c091f8e362b8e6a3fcccc32c79d35b` (MIT, Robert Lucencic).
- CPU core: `esp32emu` musashi @ `c704ab404ac582364fc8eb28c882221caf0b7a09` (MIT).
- Licenses: `components/amiga/LICENSE`, `components/musashi/LICENSE`.
- No Kickstart, Workbench or game images are included; ROMs are user supplied.
