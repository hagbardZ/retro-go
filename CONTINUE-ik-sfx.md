# IK+ fight SFX: fixed (pending on-device ear check)

## Root cause
IK+'s sampled-SFX player (AUD3) counts AUD3 interrupts: it sets a counter
($12ca) to 2, enables the AUD3 interrupt (INTENA $8400 at $16e0), then
starts DMA ($8208 at $16e8). Paula's interrupt at DMA start decrements
2->1 (leave playing); the interrupt at buffer end decrements 1->0
(handler $12cc stops DMA, points LC/LEN at a 1-word silence at $12c6).

In this emulator the AUD3 request latched during the preceding music
playback was still pending when INTENA was enabled, and the emulator
delivers it between the INTENA and DMACON writes. That stale interrupt
spent the "2->1" count before DMA even started; the real DMA-start
interrupt then read as the buffer end (1->0) and the handler stopped
the channel one line after the sample started (`fetch()` had read
exactly one word). Every grunt/punch sample ($03xxxx buffers on AUD3,
vol=64, ~0.3-0.5 s) was truncated that way; music was unaffected.

Host evidence (demo fight, frame 5147): $12ca=2 at l87, 2->1 at l91
(before DMACON on at l92), 1->0 and DMACON off at l93.

## Fix (in tree, flashed to device /dev/ttyACM0, verify by ear)
`amiga-go/components/amiga/custom.c`, INTENA case: enabling a channel's
audio interrupt bit (0->1) while that channel's DMA is off drops its
latched INTREQ bit. The request then comes from the DMA start that
follows, as the driver expects. Channels with DMA on keep pending
requests (buffer-end interrupts unaffected).

## Verification
- Host: `make -C amiga-go/components/amiga/host test` passes.
- Host IK+ demo WAV: identical to pre-fix until the first grunt
  (~91.5 s), then added left-channel voice energy at grunt times;
  clean-build WAV md5 d76ddfac6f08380fdfc29196d27f367b.
- Giana host run still reaches its intro (no regression).
- ESP32: `ninja -C amiga-go/build` OK, flashed via rg_tool
  (martendo32-ips-hdmi, /dev/ttyACM0, offset 0x9e0000).
- All temporary AUDSFX/AUDPK/I2SPK/WATCH instrumentation removed;
  `git diff` for amiga-go is just this fix + the earlier mem.c
  prefetch defer (Giana loader fix, kept).

## Still to confirm by ear on device
Punch/kick/grunt SFX in IK+ (1-player fight and demo). The bouncing-ball
pitch-ramp sound ($01375e sample) was already rendered in the host WAV.
