# Continue: Beast III + Twintris frameskip/crackle (IK+ done)

## Status summary
- IK+ fight SFX: fixed, committed, pushed, confirmed working on device.
- Optimization round 1 (audio poles int32, floppy batch, fetch fast path,
  render decimation): committed `ac6028f4`, pushed. IK+/Silkworm now show
  NO frameskip on device (user-confirmed; IK+ previously reached fs3).
- Optimization round 2 (below): implemented, host-verified, ESP-built and
  FLASHED to device (/dev/ttyACM0), user confirms improvement but Beast III
  intro still crackles a little + frameskip oscillates to 5.
  NOT yet committed.
- Twintris investigated only to the intro (see below); menu not reached yet.

## Round-2 changes (uncommitted, flashed)
Files: `amiga-go/components/amiga/{blitter.c,display.c,copper.c,mem.c,audio.c,amiga_internal.h}`,
`amiga-go/components/musashi/{CMakeLists.txt,linker.lf(new)}`.

1. Blitter copy fast path (`blit_copy_fast` in blitter.c):
   pass-through minterms (lf F0/CC/AA) under zero-fill-style disjoint/no-wrap
   guards. Unshifted: per-row memcpy. Shifted A (ash!=0, masks any): branch-free
   shift loop peeling first/last word per row (aold carries masked word).
   Beast III: 86M pass-A words/20k frames, 89% shifted — all now fast-pathed
   (was general per-word loop). Zero-fill path unchanged.
2. `bus_take_units(at, units, mask)` (mem.c): display fetch takes a whole
   line's DMA slots in one call (was ~20-80 bus_take calls/line; 253M calls
   per 50k frames in profile). Copper uses bus_take_mask(at, 0x3).
3. `log_color` O(1): `color_now[reg]` tracks latest value; fast path only
   while the line's writes arrived in beam order (`changes_ordered`, reset in
   display_line_start); out-of-order writes fall back to the original scan.
   Late-full path keeps original `now` semantics. `set_line_color` syncs color_now.
4. Audio expiry refactor (audio.c): chan.cnt countdown -> chan.exp (line-relative
   expiry) + fresh flag + au.prev_dur rebasing in audio_line. Cached next-due
   channel; per-step channel decrement loops gone. Arithmetic identical.
5. Musashi IRAM linker fragment (`components/musashi/linker.lf`, LDFRAGMENTS in
   CMakeLists): top-400 opcode handlers by Beast gprof call count (99.99% of
   executions, 46KB) placed in IRAM via `(noflash)`. IRAM 92->138KB, fits.
   m68k_execute/read-write callbacks were already IRAM (AMI_HOT/M68K_FAST_FUNC).

## Verification done (round 2)
- Host tests: `make -C amiga-go/components/amiga/host test` pass.
- Byte-identical outputs vs pre-opt baselines:
  - IK+ 6000f WAV md5 d76ddfac6f08380fdfc29196d27f367b, PPM 3305699b96c440e6d9204bbd0f7d1a64
  - Beast III intro 64000f PPM 99251647781da0814d60a67238b49590
  - Beast III gameplay 210000f PPM f203ee9171941fdf20574e5232cb523a
  - Speedball 2 20000f PPM 0328d2ee0c6cbf63ab9a596ee04fd5d9
- Host timing: Beast 64k frames 23.4s -> 19.2s cumulative (~18%).
- ESP: ninja OK, flashed OK (parttool step sometimes fails first try; just retry).

## Device evidence (user logs)
- Beast III intro: frameskip oscillates 1<->5 every few seconds, BUSY 91-99%,
  FPS total 38-56 (S skipped + R rendered). Crackle reduced vs before, still present.
- P4 is capped at 360 MHz on user's board (user checked) — do NOT suggest 400.
- PSRAM already 200MHz octal; flash 80MHz. CPU 360MHz in target sdkconfig.

## Crackle mechanism (working theory)
Emulation frame >20ms in Beast intro even at frameskip 5 (render amortized 1/6)
-> samples produced <44100/s real-time -> 261ms I2S DMA buffer (64x180 in
components/retro-go/drivers/audio/i2s.c) slowly drains -> underrun crackle.
i2s_channel_write(1000ms timeout) in driver_submit blocks main loop when queue
full (pacing OK when ahead). rg_audio_submit drops chunk if lock busy (timeout 0).

## Twintris (TWINTRIS.ADF in repo root) — profiled, round-3 opts flashed
- Reaching menu/demo on host: HOLD fire (j:10) from ~frame 3000 skips intro.
  Menu appears ~frame 25000-30000, demo (2P Tetris attract) after idle.
  Script: AMI_INPUT="3000:j:10;20000:j:0;20100:k:44:1;20500:k:44:0;22000:m:0:0:1;22500:m:0:0:0", 80000f.
  Baseline PPM (80000f): md5 2f9c53db3a3dfe5fd33209bc2369efd1.
- NOT a poll-loop pathology: host menu is the LIGHTEST segment
  (0.255 ms/f vs demo 0.35, intro 0.36). Same borderline-speed issue as Beast,
  amplified by render cost at low frameskip on device.
- Device PROF (temporary ESP counters, since removed; user-pasted):
  Twintris menu core 16.5-18.9 ms/f (run 74%, disp_end 11%, audio 6-7%);
  Beast intro core 14.8-17.6 ms/f (run 68-71%, disp_end 5-13%, audio 5-8%,
  flop 14% only during disk-load frames, then 2%).
  Core alone is already ~80-95% of the 20ms budget; render pushes it over.
- Twintris blits: 320 tiny cookie-cut (lf=0xCA) blits/frame = 46% of blit
  words. Implemented `blit_cookie_fast()` (branch-free loop, A/B/C/D,
  ash=bsh=0, no fill/desc, even strides, no wrap; reads precede write per
  word so overlap semantics match general loop).
- Also: `read_immediate_32` s_imm fast path (exact read_memory_32 semantics:
  2x bus_cycle + cpu_bus_word on low word, s_fetched untouched);
  `win16()` closed-form mask (was 16-iteration loop, called per chunk/line
  in collide()).
- Verified: host tests pass; Twintris 80k PPM byte-identical.

## Round-3 changes (uncommitted, flashed, pending user retest)
blitter.c cookie fast path; mem.c imm32 fast path; display.c win16 closed form.
(Plus round-2 items above.) ESP_PROF instrumentation in amiga.c and the
esp_timer REQUIRES in CMakeLists.txt were temporary and have been reverted.
Pending: user retests Beast intro + Twintris menu/demo crackle & frameskip;
commit+push round 2+3 once confirmed good.

## Beast III remaining next steps
1. Device PROF done (see Twintris section for numbers): core alone is
   15-19 ms/f in both games; run_line ~70% everywhere. Remaining candidates:
   - render_surface/draw spans (ESP-only cost, outside amiga_run_frame PROF;
     amortized by frameskip but causes the fs1->fs5 oscillation bursts)
   - more Musashi ops in IRAM (top400 done; next tier by calls, ~25KB headroom
     in sram_low before DRAM sections — check map before adding more)
   - display_line_end snapshot memcpy to PSRAM rows when palette-only
     changes force re-snapshot (Twintris menu dend 11% on device)
   - bus_cycle micro-opts (already inlined on ESP at -O3; verify via nm)
3. Audio-side mitigation if emulation stays borderline: investigate drain
   pacing (audio_drain after rg_system_tick in main loop; submit blocks in
   i2s_channel_write). A dedicated drain task is a bigger refactor — last resort.
4. Commit round 2 once user confirms intro crackle acceptable/gone.

## Build / flash / test commands
- Host build: `make -C amiga-go/components/amiga/host -j4 build/ami_host`
- Host tests: `make -C amiga-go/components/amiga/host test`
- ESP build:
  `export IDF_PATH="$HOME/.espressif/v5.5.4/esp-idf" && . "$IDF_PATH/export.sh" && ninja -C amiga-go/build`
- Flash:
  `python3 rg_tool.py --target martendo32-ips-hdmi --port /dev/ttyACM0 flash amiga-go`
  (source export.sh first; retry if parttool step fails)
- Beast host script (gameplay): AMI_INPUT click at 8200, up+fire pulses,
  AMI_INSERT A@115000 / B@150000, j:8 from 155000; 210000 frames.
  ADF copies in /tmp/opencode/beast (A*.adf/B.adf) — always run from copies,
  the emulator writes to DF0 images.

## Unrelated dirty tree (leave alone)
.codex/config.toml, deleted CONTINUE*.md + Porting_*.md, MANUAL odt,
themes/default/SplashScreen.png, untracked ADFs/ROM/GameTest.txt,
themes/SpashScreen/, stella/dependencies.lock, this file.
