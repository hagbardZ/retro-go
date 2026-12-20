/* Disk accesses between line ends, with a generated blank ADF. No ROM needed. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "amiga_internal.h"

static uint8_t chip[512 * 1024];
static int failures;

#define CHECK(cond, message) do { \
    if (!(cond)) { failures++; fprintf(stderr, "FAIL: %s\n", message); } \
} while (0)

void m68k_host_instruction(unsigned int pc) { (void)pc; }

static void setup(const char *path)
{
    amiga_floppy_eject(0);
    memset(&ami, 0, sizeof(ami));
    memset(chip, 0x5A, sizeof(chip));
    ami.chip = chip;
    ami.chip_size = sizeof(chip);
    ami.chip_mask = sizeof(chip) - 1;
    floppy_reset();
    CHECK(amiga_floppy_insert(0, path), "insert blank disk");
    /* a swap (any insert after the first) stays empty for 2 s of
     * emulated time first: run that out here, then rebase the disk's
     * clock back so the checks below start at the usual small times */
    floppy_sync(7093790 * 2 + 1000000);
    floppy_rebase(7093790 * 2 + 1000000);
    ami.dmacon = DMA_EN | DMA_DSK;
}

static void arm(int at)
{
    floppy_write(0x020, 0, at);
    floppy_write(0x022, 0x1000, at);
    floppy_write(0x024, 0x8002, at);
    floppy_write(0x024, 0x8002, at);
}

int main(void)
{
    char path[] = "/tmp/esp32ami-floppy-XXXXXX";
    int fd = mkstemp(path);
    if (fd < 0) { perror("mkstemp"); return 1; }
    int sized = ftruncate(fd, 901120);
    close(fd);
    if (sized) { perror("ftruncate"); unlink(path); return 1; }

    setup(path);
    floppy_control(0xFF, 0x77);          /* DF0 selected, motor on, side 0 */
    arm(300);                          /* first word (clock 224) already passed */
    floppy_sync(454);
    CHECK(chip_read16(0x1000) == 0xAAAA, "word at clock 448 reaches DMA");
    CHECK(chip_read16(0x1002) == 0x5A5A, "DMA must not capture the word before it started");
    CHECK(!(ami.intreq & INT_DSKBLK), "two-word DMA must still be active");
    floppy_sync(454);
    CHECK(chip_read16(0x1002) == 0x5A5A, "syncing the same time must not advance DMA");
    floppy_sync(400);
    CHECK(chip_read16(0x1002) == 0x5A5A, "a CPU overshoot must not move the disk backwards");
    floppy_rebase(454);                 /* same phase on the next frame */
    floppy_sync(218);                   /* absolute clock 672: the next word */
    CHECK(chip_read16(0x1002) == 0xAAAA, "DMA continues across a frame boundary");
    CHECK(ami.intreq & INT_DSKBLK, "second word completes DMA");

    /* A DSKSYNC write covers the words that went by up to the write: the
     * new sync must not be taken back over them when the line is next
     * brought up to date. The gap's words are all $AAAA, so a sync written
     * at clock 700 would match the words at 448 and 672 if the disk were
     * left behind at 300. */
    setup(path);
    floppy_control(0xFF, 0x77);         /* DF0 selected, motor on, side 0 */
    floppy_sync(300);                   /* the word at clock 224 has gone */
    ami.intreq = 0;
    floppy_write(0x07E, 0xAAAA, 700);   /* ... and those at 448 and 672 */
    floppy_sync(701);                   /* no word falls between the two */
    CHECK(!(ami.intreq & INT_DSKSYN), "a late DSKSYNC must not match the words before it");
    CHECK(!(floppy_dskbytr() & 0x1000), "nor leave DSKBYTR's word-equal set");
    floppy_sync(900);                   /* the word at clock 896 */
    CHECK(ami.intreq & INT_DSKSYN, "the next word matches the new sync");
    CHECK(floppy_dskbytr() & 0x1000, "DSKBYTR reports the new sync's match");

    /* A disk swap: the drive shows empty (not ready, /CHNG low, a step
     * while empty does not clear /CHNG) for 2 s of emulated time, then
     * the new disk is in (/CHNG low until stepped past). Software checks
     * for that empty state between disks; a same-instant swap is
     * invisible to it (Zack McKracken's disk 2, Flashback's, ...). */
    setup(path);
    floppy_control(0xFF, 0x77);         /* DF0 selected, motor on, side 0 */
    floppy_sync(3000000);               /* past the 400 ms spinup */
    uint8_t st = floppy_status();
    CHECK(!(st & 0x20), "ready with a disk in and the motor spun up");
    CHECK(!(st & 0x04), "/CHNG low: boot disk not yet stepped past");
    CHECK(amiga_floppy_insert(0, path), "swap a disk in");
    CHECK(amiga_floppy_path(0) == NULL, "drive shows empty right after a swap request");
    st = floppy_status();
    CHECK(st & 0x20, "not ready while empty, motor on");
    CHECK(!(st & 0x08), "write-protect sensed with no disk");
    CHECK(!(st & 0x04), "/CHNG low while empty");
    floppy_control(0x77, 0x76);         /* step pulse while empty */
    floppy_control(0x76, 0x77);
    CHECK(!(floppy_status() & 0x04), "/CHNG stays low: a step while empty does not clear it");
    int now = 3000000;
    floppy_sync(now += 7093790);        /* 1 s of the empty spell */
    CHECK(amiga_floppy_path(0) == NULL, "still empty during the swap delay");
    floppy_sync(now += 7093790);        /* past 2 s: the disk appears */
    CHECK(amiga_floppy_path(0) != NULL, "swapped disk appears after the empty spell");
    floppy_sync(now += 3000000);        /* and spins up */
    st = floppy_status();
    CHECK(!(st & 0x20), "ready again once spun up");
    CHECK(!(st & 0x04), "/CHNG low at the new disk until stepped past");
    floppy_control(0x77, 0x76);         /* step past the change */
    floppy_control(0x76, 0x77);
    CHECK(floppy_status() & 0x04, "/CHNG high after a step past the change");

    /* Drive presence: DF1: with no disk reads absent (/RDY high with
     * the motor off, so its ID reads $FFFFFFFF and Kickstart refuses
     * the unit; DOS then has no DF1: to complain "no disk present in
     * unit 1" about), DF0: always reads present, DF1: with a disk in
     * reads present */
    floppy_control(0x77, 0xEF);         /* DF1 selected, motor off */
    CHECK(floppy_status() & 0x20, "DF1 absent without a disk");
    floppy_control(0xEF, 0xF7);         /* DF0 selected, motor off */
    CHECK(!(floppy_status() & 0x20), "DF0 present (the internal drive)");
    CHECK(amiga_floppy_insert(1, path), "insert into DF1");
    floppy_control(0xF7, 0xEF);         /* DF1 selected, motor off */
    CHECK(!(floppy_status() & 0x20), "DF1 present with a disk in");
    amiga_floppy_eject(1);

    amiga_floppy_eject(0);
    unlink(path);
    puts(failures ? "floppy checks failed" : "all floppy timing checks passed");
    return failures != 0;
}
