# Martendo32 – User Manual

![Martendo32 Black Edition](assets/Martendo32_Front.jpg)

The Martendo32 is a handheld retro console. It plays games for classic
consoles and home computers from a microSD card, shows them on its 2.8"
IPS display or on a TV via mini-HDMI, and plays the sound through its
speaker, headphones or Bluetooth headphones.

---

## 1. At a glance

| Part | Purpose |
| --- | --- |
| 2.8" IPS display (320×240) | Game and menu display |
| D-Pad, **A**, **B**, **START**, **SELECT** | Controls |
| Volume wheel (right side) | Analogue volume control |
| Power slide switch | On / Off |
| **RESET** button | Restart (inside the housing) |
| **BOOT** button | Service/flash mode only (inside the housing) |
| mini-HDMI socket | Video output to TV/monitor, video only (Black Edition) |
| USB-C socket | Charging and firmware service port |
| USB-A socket | Gamepads, keyboard, mouse, USB stick (Black Edition) |
| 3.5 mm / 2.5 mm headphone jack | Audio output, switches the speaker off |
| microSD slot | Games, music, saves, settings |
| Charge LED (red) | Lights while the battery is charging |
| Charge LED (green) | Lights when the battery is full |
| Bluetooth LED (green) | Bluetooth status of the audio link (Black Edition) |
| Aspect switch | Changes the picture format of the HDMI output |

Optional accessories: two analogue thumbsticks and an HDMI breakout.

**Note:** The USB-A host port, Bluetooth audio and the mini-HDMI output
are only available on the new **Martendo32 Black Edition**. The standard
model does not have these three features.

![Connections at a glance: headphone jack, USB-C (charging/service), USB-A (host), mini-HDMI (video)](assets/Martendo32_Jacks.jpg)

![Rear view: red button = HDMI aspect ratio, white buttons = L/R shoulder buttons (mouse buttons in the Amiga emulator)](assets/Martendo32_Back.jpg)

---

## 2. First steps

### Charge the battery

1. Connect a 5 V USB power supply to the **USB-C** socket.
2. The red LED shows that the battery is charging.
3. When the green LED lights up, the battery is full.

The battery charges even when the power switch is off. You can play while
charging.

### Insert the microSD card

The microSD card holds your games, music, save files and settings. Insert
it into the slot until it clicks into place. Do not remove the card while
a game is running – save your progress first.

The card is recognised automatically. If the card is missing or
unreadable, the launcher stays empty and shows no games.

### Switch on

1. Slide the power switch to **ON**.
2. The Martendo32 starts and shows the launcher after a few seconds.
3. To switch off, quit the running game and slide the switch back.

If the device does not react, slide the power switch **OFF** and back
**ON**.

---

## 3. Controls

![Button labels on the Martendo32](assets/Martendo32_Buttons.png)

![Right side: microSD card socket, volume wheel and power slide switch](assets/Martendo32_Side.jpg)

### In the launcher and in menus

| Button | Function |
| --- | --- |
| D-Pad up/down | Move the selection |
| D-Pad left/right | Previous / next page in a list, previous / next tab in the start screen |
| **A** | Confirm, open |
| **B** | Back, cancel |
| **START** | Next tab |
| **SELECT** | Previous tab |
| **START + SELECT** | **MENU** – opens *About* in the launcher |
| **START + A** | **OPTION** – opens *Options* in the launcher |

### In a game

Press **START + SELECT** (MENU) to open the in-game menu:

| Entry | Function |
| --- | --- |
| Save & Continue | Save to one of 4 slots, keep playing |
| Save & Quit | Save, then return to the launcher |
| Load game | Load one of 4 slots |
| Reset | Soft reset (emulated reset button) or hard reset |
| Options | Display, sound and emulator settings |
| About | Version and system information |
| Quit | Return to the launcher without saving |

Some systems (for example SNES) have more buttons than the device. Extra
buttons are reached with combinations such as **B + MENU**. The button
layout can be changed under *Options → Controls* of the emulator.

If a game hangs, hold **MENU** (START + SELECT) for a few seconds. After
the message "App unresponsive…" appears, keep holding to quit the game.

---

## 4. The launcher

The start screen has one tab per system plus **Favorites** and
**Recently played**. Use **SELECT / START** or left/right to switch tabs.

Select a game with **A**:

| Entry | Function |
| --- | --- |
| Resume game | Continue from the last save state |
| New game | Start from the beginning |
| Add favorite / Del favorite | Add to or remove from *Favorites* |
| Delete save | Delete save states and the battery save of this game |
| Properties | File size, checksum, delete file |

*Recently played* remembers the last games automatically.

### Options (START + A)

| Entry | Function |
| --- | --- |
| Brightness | Screen brightness |
| Bluetooth | Bluetooth audio (see section 6) |
| Volume | Volume in steps |
| Audio out | Select the audio output |
| Font type / Theme | Look of the menus |
| Show clock | Time in the status bar |
| Timezone | Time zone for the clock |
| Language | English, Français, Deutsch |
| LED options | On-screen indicator settings |
| Launcher options | Preview, scroll mode, start screen, hidden tabs, startup app |

### About (START + SELECT)

Shows version, build date, target and website. From here you can also
reset the settings or open the debug menu.

### Favorites and previews

Games in *Favorites* and *Recently played* show a preview image if one
exists. Preview images are optional and are stored on the SD card (see
section 7).

---

## 5. Games on the SD card

Games are stored **one folder per system**:

```
/sd/roms/nes/    Nintendo Entertainment System   .nes .fc .fds
/sd/roms/snes/   Super Nintendo                   .smc .sfc
/sd/roms/gb/     Game Boy                         .gb
/sd/roms/gbc/    Game Boy Color                   .gbc
/sd/roms/gba/    Game Boy Advance                 .gba
/sd/roms/gw/     Game & Watch                     .gw
/sd/roms/sms/    Sega Master System               .sms .sg
/sd/roms/gg/     Sega Game Gear                   .gg
/sd/roms/md/     Sega Mega Drive / Genesis        .md .gen .bin
/sd/roms/col/    ColecoVision                     .col .rom
/sd/roms/pce/    PC Engine                        .pce
/sd/roms/lnx/    Atari Lynx                       .lnx
/sd/roms/a26/    Atari 2600                       .a26 .bin
/sd/roms/ngp/    Neo Geo Pocket (Color)           .ngp .ngc
/sd/roms/msx/    MSX                              .rom .mx1 .mx2 .dsk
/sd/roms/c64/    Commodore 64                     .crt .prg .d64 .t64
/sd/roms/amiga/  Commodore Amiga                  .adf .hdf .rp9
/sd/roms/psx/    PlayStation                      .chd .bin
/sd/roms/doom/   DOOM                             .wad
/sd/roms/duke3d/ Duke Nukem 3D                    .grp
/sd/roms/quake/  Quake                            .pak
/sd/roms/quake2/ Quake II                         .pak
/sd/roms/sm64/   Super Mario 64                   .z64
/sd/roms/mk64/   Mario Kart 64                    .z64 .n64 .v64
/sd/roms/celeste/ Celeste                         .p8
/sd/roms/opentyrian/ OpenTyrian                   .cdt
/sd/roms/cannonball/ OutRun                       .ball
/sd/roms/openlara/ Tomb Raider                    .tr1
/sd/roms/classicube/ ClassiCube                   .sh
/sd/roms/thumbycraft/ ThumbyCraft                 .sh
/sd/roms/gtavc/  GTA Vice City                    .bin .gta
/sd/roms/apps/   Additional apps                  .bin .elf
```

ZIP archives are accepted for many systems. Games can be sorted into
sub-folders inside a system folder.

The folder names are fixed – if a folder is missing or named differently,
the matching tab stays empty. The launcher shows the expected folder and
file extensions when a tab is empty.

**Important:** Only use ROMs and images that you own legally.

---

## 6. Sound

### Speaker, headphones and volume

The built-in speaker is mono. The volume wheel on the side sets the
volume; the *Volume* entry in the options menu does the same in steps.

As soon as headphones are plugged into the jack, the speaker is muted.
The socket is switched, so sound returns to the speaker when the
headphones are removed.

### Bluetooth headphones

The **Martendo32 Black Edition** can send the sound to Bluetooth
headphones or a Bluetooth speaker (A2DP).

1. Put the headphones into pairing mode.
2. Open *Options → Bluetooth* (launcher or MP3 player).
3. Choose *Search devices* and select your headphones.
4. The status shows *Connected: …*.

The last device is reconnected automatically on the next start. Use
*Disconnect* to end the connection, *Reconnect last* to connect again.

The Bluetooth menu is available in the launcher and in the MP3 player.
The green LED shows the state of the Bluetooth link. Volume, display and
the speaker/headphone switch keep working as usual; the audio stream is
simply sent to the Bluetooth device.

---

## 7. Music, pictures and more

### MP3 player

Copy your MP3 files to:

```
/sd/music/
```

Open the **MP3 Player** tab and pick a title. On the Black Edition you
can also connect a USB stick with music – it is mounted automatically and its titles are added
to the playlist; the file picker then starts on the USB stick.

### Preview images (optional)

Preview images are PNG files in:

```
/sd/romart/<system>/<game name>.png
```

Example: `/sd/romart/snes/Super Mario World.png`. The system names match
the folder names from section 5.

### Save files and settings

| Content | Location |
| --- | --- |
| Battery saves (SRAM) | `/sd/retro-go/saves/` |
| Save states and previews | `/sd/retro-go/saves/` |
| Settings | `/sd/retro-go/config/` |
| Themes | `/sd/retro-go/themes/` |
| Borders | `/sd/retro-go/borders/` |
| Cache | `/sd/retro-go/cache/` |

Back up the whole SD card regularly. Saves live on the card, so a lost or
damaged card also means lost progress.

---

## 8. TV output (mini-HDMI)

The mini-HDMI output is only available on the **Martendo32 Black
Edition**. Connect it to a TV or monitor with a mini-HDMI cable.

- The HDMI output carries **video only**. The sound continues to come
  from the speaker, the headphones or the Bluetooth device.
- The aspect switch changes the picture format on the TV – typically
  between 4:3 and a stretched widescreen view.
- The internal IPS display keeps working while HDMI is connected.

---

## 9. USB accessories (USB-A)

The USB-A host port is only available on the **Martendo32 Black
Edition**. It supplies 5 V to the connected device and accepts:

- USB gamepads (also several at once via a USB hub)
- USB keyboards and mice
- USB sticks (for example for music)

Connect the accessory and switch the device on, or plug it in while the
launcher is open. Devices are recognised automatically.

---

## 10. Display settings in a game

Under *Options* in the in-game menu you find:

| Entry | Function |
| --- | --- |
| Scaling | Off, Fit, Full, Zoom |
| Factor | Fine adjustment in zoom mode |
| Filter | Image filter (e.g. scanlines) |
| Border | Decorative frame around the picture |
| Speed | Emulation speed in 0.5× steps (slow motion / fast forward) |
| Overclock | CPU clock – only change if a game stutters |
| Emulator options | Settings of the running emulator (sound, controls, …) |

The launcher remembers these settings per game.

---

## 11. Battery and charging

- Built-in 1S lithium-ion battery, charged via USB-C with a standard 5 V
  USB power supply.
- Charging current is about 600 mA. A weak charger charges slowly; a
  powerful charger does not charge faster.
- Red LED = charging, green LED = full.
- The battery level is shown in the status bar; when the battery gets
  low, a warning appears on screen. Save your game and charge the device.
- Charging works with the power switch off. The device only runs when the
  switch is on.
- Do not leave the device in direct sunlight or in a hot car. Do not
  open the battery compartment; the battery is not user-replaceable.

---

## 12. Firmware

This model is delivered without online update: an update over Wi-Fi is
not part of this version. Firmware updates are installed over the USB-C
service port with a flashing tool, as described in the delivery documents.
The BOOT button for flash mode is inside the housing; this requires
opening the device.

If an update file is provided on the SD card, it belongs in:

```
/sd/retro-go/updates/
```

---

## 13. Recovery and troubleshooting

### Recovery mode

Hold **SELECT** while switching the device on. The recovery menu offers:

| Entry | Function |
| --- | --- |
| Reset all settings | Deletes settings and cache, keeps games and saves |
| Reboot to factory | Restarts into the factory application |
| Reboot to launcher | Restarts normally |

### Problems and solutions

| Problem | Solution |
| --- | --- |
| Device does not switch on | Charge the battery, check the power switch (RESET is only inside the housing) |
| No games in a tab | Check folder name and file extension (section 5) |
| SD card not recognised | Re-insert the card, check it on a PC, use FAT32 |
| Game hangs | Hold MENU (START + SELECT) until the game quits |
| Game runs slowly | Lower the scaling, enable frameskip via speed, or use a different core setting |
| No sound | Check volume wheel, *Audio out* and the headphone jack |
| No Bluetooth connection | Put headphones into pairing mode, search again |
| No HDMI picture | Check the cable, switch the TV to the right input, try the aspect switch |

---

## 14. Technical data

| Item | Value |
| --- | --- |
| Display | 2.8" IPS, 320×240 |
| Storage | microSD card |
| Video output | mini-HDMI, video only (Black Edition) |
| Audio | Mono speaker (2.5 W), stereo headphone jack, Bluetooth A2DP (Black Edition) |
| Controls | D-Pad, A, B, START, SELECT, volume wheel; optional analogue thumbsticks |
| Ports | USB-C (charging/service), headphone jack, microSD; USB-A (host) and mini-HDMI on Black Edition |
| Battery | 1S lithium-ion, charged via USB-C |
| Extras | HDMI aspect switch; RESET and BOOT buttons inside the housing |

---

## 15. Note

Retro-Go is an open-source firmware project. Only use ROMs, BIOS files
and images that you are legally allowed to use. The manufacturer is not
responsible for damage caused by unsupported power supplies, modified
firmware or improper handling.
