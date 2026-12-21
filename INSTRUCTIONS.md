# Martendo32 – How to Play

Controls and playing instructions for every emulator and game on the Martendo32
(Retro-Go). This manual covers **how to play** — button assignments, in-game
menus, save states and special keys. It deliberately does not cover installation
or firmware updates.

- [1. The buttons](#1-the-buttons)
- [2. Launcher](#2-launcher)
- [3. The in-game Retro-Go menu](#3-the-in-game-retro-go-menu)
- [4. Console systems](#4-console-systems)
- [5. Commodore 64 (frodo)](#5-commodore-64-frodo)
- [6. Commodore Amiga (amiga-go)](#6-commodore-amiga-amiga-go)
- [7. MSX (fmsx)](#7-msx-fmsx)
- [8. PlayStation (pcsx_rearmed)](#8-playstation-pcsx_rearmed)
- [9. 3D games: Quake, Quake II, Duke Nukem 3D, Tomb Raider, Minecraft (ClassiCube), ThumbyCraft](#9-3d-games)
- [10. Nintendo 64: Super Mario 64 & Mario Kart 64](#10-nintendo-64)
- [11. Racing & action: Carmageddon, GTA Vice City, OutRun, Celeste, OpenTyrian](#11-racing-action-games)
- [12. DOOM](#12-doom-prboom-go)
- [13. MP3 player](#13-mp3-player)
- [14. USB accessories](#14-usb-accessories)

## 1. The buttons

The Martendo32 has a D-pad, face buttons **A**, **B**, **X**, **Y**, shoulder
buttons **L**/**R**, **START** and **SELECT**. There are no dedicated
MENU/OPTION buttons — they are **button combinations**:

| Combination | Meaning |
| --- | --- |
| **START** + **SELECT** held together | **MENU** — in the launcher: *About*; in a game: Retro-Go game menu (tap **MENU** in games that have their own menu first, see the game sections) |
| **START** + **A** | **OPTION** — in the launcher: *Options*; in a game: Retro-Go options |

> Because MENU and OPTION are chords, a few games use *hold* gestures instead
> (e.g. hold **START** in amiga-go and frodo). Those are documented per game
> below.

## 2. Launcher

| Button | Function |
| --- | --- |
| D-pad up/down | Move the selection |
| D-pad left/right | Previous/next page; previous/next tab on the start screen |
| **A** | Confirm / open (starts the selected game) |
| **B** | Back / cancel |
| **START** | Next tab |
| **SELECT** | Previous tab |
| **START**+**SELECT** (MENU) | *About* (version, build, target; reset settings / debug menu) |
| **START**+**A** (OPTION) | *Options* (brightness, Bluetooth, volume, themes, language, launcher settings) |

Selecting a game entry with **A** offers: *Resume game* (last save state), *New
game*, *Add/Remove favorite*, *Delete save* and *Properties* (file size,
checksum, delete file). The start screen has one tab per system plus *Favorites*
and *Recently played*.

## 3. The in-game Retro-Go menu

Press **MENU** (**START**+**SELECT**) in a game (some games use a short MENU
press for their own menu first — see their sections):

| Entry | Function |
| --- | --- |
| Save & Continue | Save to one of 4 slots, keep playing |
| Save & Quit | Save, then return to the launcher |
| Load game | Load one of 4 slots |
| Reset | Soft reset (emulated reset button) or hard reset |
| Options | Display, sound and emulator settings for the running game |
| About | Version and system information |
| Quit | Return to the launcher without saving |

Under *Options* you will typically find: *Scaling* (fit/ full/zoom), *Filter*,
*Border*, *Speed* (slow motion/ fast-forward in 0.5× steps), *Overclock*, and
*Emulator options* (sound, controls…). Settings are remembered per game. Control
layouts can be changed under *Options → Controls*.

> **Game hangs?** Hold MENU (**START**+**SELECT**) for a few seconds; after the
> “App unresponsive…” message, keep holding to quit the game.

**Recovery mode:** hold **SELECT** while switching the device on. The recovery
menu offers *Reset all settings*, *Reboot to factory* and *Reboot to launcher*.

## 4. Console systems

For the classic console emulators the handheld gamepad maps directly to the
original controller. Extra buttons of systems with more inputs (e.g. SNES
X/Y/L/R) are part of the normal layout; anything missing on your device layout
can be reached with button combinations and remapped under *Options → Controls*
in the in-game menu.

| System | Controls |
| --- | --- |
| NES, Game Boy, Game Boy Color, Game & Watch | D-pad, **A**, **B**, **START**, **SELECT** |
| Game Boy Advance | D-pad, **A**/**B**, **X** or **L** = L, **Y** or **R** = R, **START**/**SELECT** |
| SNES | D-pad, **A**/**B**/**X**/**Y**, **L**/**R**, **START**/**SELECT** |
| Master System, Game Gear | D-pad, **A** (Button 1), **B** (Button 2), **START** (Pause) |
| Mega Drive / Genesis | D-pad, **A**/**B** (+ **X** = C in 6-button mode), **START**; mode selectable in Emulator options |
| PC Engine | D-pad, **A**/**B** (I/II), **START**/**SELECT** (Run/Select) |
| ColecoVision | D-pad (joystick), **A**/**B** (fire buttons), **START**/**SELECT**; keypad games use the on-screen controls offered by the emulator |
| Atari Lynx | D-pad, **A**/**B**, **START**/**SELECT** (Option/Pause) |
| Atari 2600 (Stella) | D-pad = joystick, **A**/**B** = Fire, **SELECT** = Console Select, **START** = Console Reset |
| Neo Geo Pocket (Color) | D-pad, **A**/**B**, **START**/**SELECT** |

## 5. Commodore 64 (frodo)

| Handheld control | C64 action |
| --- | --- |
| D-pad | Joystick directions |
| **A** or **B** | Joystick fire |
| Short **START** (tap, sends on release) | F1 |
| **SELECT** | Space |
| **Y** or **L** / **X** or **R** | F1 / Space |
| **START**+**SELECT** | RUN/STOP |
| **START**+**A** / **START**+**B** | Y / N |
| **SELECT**+**A** | Return |
| Hold **START** 700 ms | Open the virtual C64 keyboard |
| MENU / OPTION | Retro-Go game menu / options menu |

Some C64 games use joystick port 1, others port 2 (default). If a title screen
works but the game does not respond, change *Joystick* under Emulator options.
The key chords take priority over joystick fire. **Virtual keyboard:** hold
START until it appears; D-pad moves, **A** types the highlighted character,
**B** closes. It stays open and remembers the cursor position. **USB keyboard:**
letters/digits/punctuation type (Shift supported), Enter = Return, Backspace =
DEL/INST, Esc = RUN/STOP, Tab = CTRL, arrow keys = joystick, Ctrl = fire.

## 6. Commodore Amiga (amiga-go)

| Control | Function |
| --- | --- |
| D-pad / **A** / **B** | Joystick (port 2); **X**/**Y** = second fire button |
| Second USB gamepad | Player 2 joystick on port 1 (while connected, the mouse steps aside) |
| D-pad + **L**/**R** | Amiga mouse movement (port 1); L/R = mouse buttons. The same directions also feed the joystick |
| Short **START** / **SELECT** tap | Return / Space (sent on release) |
| Hold **START** 700 ms | Open the onscreen keyboard |
| Hold **SELECT** 700 ms | Open the change-disk picker |
| USB mouse | Drives the Amiga mouse (relative motion, left/right/middle buttons) |
| USB keyboard | Full native Amiga keyboard (Workbench and keyboard software work); F1–F10, cursor keys, Caps Lock, Delete, Help and numeric keypad mapped; F12 opens the Retro-Go game menu |

### Onscreen keyboard

For use without a USB keyboard (it also works when one is connected). Open with
hold-**START** or *Options → Virtual keyboard*:

| Button | Action |
| --- | --- |
| D-pad | Move the cursor |
| **A** | Type the highlighted character / send the highlighted F-key |
| **Y** | Toggle the Shift layer (uppercase letters and symbols) |
| **X** | Backspace (DEL) |
| **START** / **SELECT** | Return / Space |
| **B** | Close the keyboard |

The six rows contain digits, QWERTY letters, `;` `,` `.` `/`, a symbol row
(`` - = [ ] \ ' ` ``), their shifted counterparts on the Shift layer, and a
bottom row of ten **F** cells — left to right these send **F1–F10**. Ctrl, the
Amiga keys, Help, the cursor keys and the numeric keypad are only available on a
connected USB keyboard.

### Changing disks

Hold **SELECT** 700 ms (or use *Options → Disk 1 / Eject disk*). In the picker:
UP/DOWN navigate (hold to repeat), LEFT/RIGHT page by 10, **A** inserts the
highlighted ADF/RP9 image, **B** cancels. The running Amiga recognizes swapped
disks on the next access (e.g. when a game or Workbench asks for the next disk).

## 7. MSX (fmsx)

Gamepad buttons map to the MSX joystick/controls; games that need the MSX
keyboard use the keyboard controls offered via the emulator options and control
mapping (*Options → Controls* in the in-game menu). **START** and **SELECT** map
to the MSX START/SELECT equivalents where the software uses them.

## 8. PlayStation (pcsx_rearmed)

| Retro-Go input | PlayStation input |
| --- | --- |
| D-pad | D-pad |
| **A** / **B** | Circle / Cross |
| **X** / **Y** | Triangle / Square |
| **L** / **R** | L1 / R1 |
| **START** / **SELECT** | Start / Select |
| MENU / OPTION | Retro-Go game menu / options menu |

Notes: L2/R2 and analog sticks are not exposed by the current mapping — games
that require them may not be fully playable. There is a shared 128 KiB memory
card in slot 1 for all games (in-game saves), plus normal Retro-Go save states.
Sound has *Fast* and *Accurate* settings; the CPU cycle multiplier and frameskip
can trade accuracy for speed in demanding scenes.

## 9. 3D games

### Quake

| Button | Action |
| --- | --- |
| D-pad | Move and turn; navigate native menus |
| **A** | Fire; accept/yes in menus |
| **B** | Jump / swim up; back/no in menus |
| **X** / **START** (hold) | Swim down |
| **Y** / **SELECT** | Next weapon |
| **L**/**R** | Strafe |
| Short MENU / hold MENU 500 ms | Quake menu / Retro-Go game menu |
| Hold OPTION 500 ms | Retro-Go options menu |

### Quake II

| Button | Action |
| --- | --- |
| D-pad up/down | Move forward / backward |
| D-pad left/right | Turn left / right |
| **A** | Fire |
| **B** | Jump |
| **X** (hold) | Crouch |
| **Y** | Use selected inventory item |
| **L**/**R** | Strafe left / right |
| **START** / **SELECT** | Next inventory item / next weapon |
| Short MENU / hold MENU 500 ms | Quake II menu / Retro-Go game menu |
| OPTION (where available) | Retro-Go options |

In Quake II menus: D-pad navigates, **A** confirms (also confirms the Quit
prompt and returns to the launcher), **B** goes back.

### Duke Nukem 3D

| Button | Action |
| --- | --- |
| D-pad up/down/left/right | Move forward/backward, turn left/right |
| **A** | Fire weapon |
| **B** | Jump / swim down / fly down |
| **X** (or OPTION) | Crouch / swim up / fly up |
| **Y** | Toggle jetpack |
| **L**/**R** | Strafe left / right |
| **SELECT** | Cycle weapon |
| **START** (short tap) | Use / open / flip switch |
| MENU | Toggle game menu |

**Shift mode (hold START 500 ms):** movement continues during the initial hold,
then the buttons become hotkeys (an “Hotkey Active” message appears): START+UP
use inventory item; START+DOWN toggle jetpack; START+LEFT/RIGHT previous/next
inventory item; START+B look down; START+X/OPTION look up. The game also has a
cheat & warp menu (god mode, all items/weapons, no clip, episode/level warp —
cycle levels with D-pad left/right, warp with **A**).

### Tomb Raider (OpenLara)

| Button | Action |
| --- | --- |
| D-pad | Move / turn (game defaults) |
| **A** / **B** | Action buttons (jump/grab etc. per game defaults) |
| **X** or **SELECT** | Duck |
| **Y** or **START** | Draw / holster weapon |
| **L** / **R** | Shoulder actions (step/strafe) |
| MENU | Inventory / Passport |
| OPTION | Roll |

Saving: open the Passport (inventory) — page 0 *SAVE PROGRESS*, page 1 *LOAD
PROGRESS*, page 2 *EXIT TO TITLE*. Saves are managed automatically.

### Minecraft Classic (ClassiCube)

Normal mode (START acts as modifier for look/strafe):

| Button | Action |
| --- | --- |
| D-pad up/down | Walk forward / backward |
| D-pad left/right | Turn left / right |
| **B** | Jump |
| **A** | Build or destroy block (depending on mode) |
| **OPTION** | Toggle build/destroy mode |
| **R** / **L** | Mine/destroy (left-click shortcut) / place block (right-click shortcut) |
| **SELECT** | Open/close block inventory |
| **START** tap | Cycle hotbar slot |
| MENU | Game pause menu |

Hold START as modifier: START+D-pad up/down look up/down; START+D-pad left/right
strafe; START+A cycle hotbar slot; START+B cycle camera perspective (first/third
person). In menus: D-pad navigate, **A** confirm, **B** back/close.

### ThumbyCraft

Minecraft-style voxel survival/creative game with a real-time 3D raycaster:
procedural worlds in 8 biomes, mining, building, crafting, furnaces, chests,
mobs, a day/night cycle, redstone contraptions (TNT, pistons, doors, ladders,
levers, pressure pads) and a built-in synthesized soundtrack.
Self-contained — no ROMs or asset files needed. To make it appear in the
launcher, create an (empty) `ThumbyCraft.sh` in `/sd/roms/thumbycraft/` on the
SD card. On the title screen pick **New World** or one of the 4 save slots
with the D-pad and press **A**. Worlds and settings are stored automatically
under `/sd/retro-go/saves/thumbycraft/`.

| Button | Action |
| --- | --- |
| D-pad | Look / move (depends on the control scheme) |
| **A** | Action / confirm (mine, attack, interact; jump in some schemes) |
| **B** | Secondary action / back |
| **SELECT** or **L** | Left shoulder |
| **START** or **R** | Right shoulder |
| MENU (tap) | Open/close the in-game menu (Inventory, Craft, Controls, Save/Load, Options) |
| Hold MENU + **SELECT**/**START** | Cycle hotbar slot |
| Hold MENU + **A** | Toggle fly mode (Creative mode only) |
| OPTION | Retro-Go system menu |

Six control schemes (switch anytime under *Menu → Controls*; the choice is
saved automatically): **Classic** (shoulders walk, D-pad look), **Classic
flip** (shoulders swapped), **Walk + strafe** and **Walk + turn** (D-pad
moves, hold a shoulder to look), **Console + turn** and **Console + strafe**
(**B** looks, **A** jumps, shoulders place/break blocks).

Saving works through the in-game menu only (*Save world* / *Load world*, 4
slots — Retro-Go save states are not used); auto-save (Off / 60s / Idle /
Event) can be configured there. Settings (control scheme, Invert Y, FPS
readout, render toggles, music, volume, auto-save) persist when the menu
closes.

## 10. Nintendo 64

### Super Mario 64

| Button | Action |
| --- | --- |
| D-pad | Move (stick) / navigate menus |
| **A** | A button (jump) |
| **B** | B button (punch / grab) |
| **SELECT** | Z trigger (crouch) |
| **START** | Start (pause) |
| MENU / OPTION | Retro-Go game menu / options menu |

### Mario Kart 64

| Button | Action |
| --- | --- |
| D-pad | Steer / navigate menus |
| **A** | Accelerate / confirm |
| **B** | Brake, reverse / cancel |
| **X** or **L** | Use item (Z) |
| **R** | Hop / drift |
| **Y** | Look behind (C-up) |
| **SELECT** | Cycle race HUD (C-right) |
| **START** | Pause / start |
| MENU / OPTION | Retro-Go game menu / options menu |

Gameplay renders at 160×120 (menus/HUD at 320×240 where enabled); let the
first-run asset extraction finish before first play.

## 11. Racing & action games

### Carmageddon (carma-go)

| Button | During a race |
| --- | --- |
| D-pad left/right | Steer |
| D-pad up/down | Repair / recover |
| **A** | Accelerate |
| **B** | Brake or reverse |
| **SELECT** or **X** | Handbrake |
| **START** | Cycle chase distance and cockpit (where available) |
| Tap MENU / hold MENU | Pause race / Retro-Go game menu |
| OPTION | Retro-Go options |
| **Y** | Map |
| **L**/**R** | Orbit the chase camera |

In menus: D-pad navigates, **A** or START confirms, tap MENU goes back. Use the
game's own save menu for named career saves; Retro-Go Save & Continue/Quit
capture the career checkpoint at the start of the current race. Optional
soundtrack: `MUSIC/Track02.wav` … `Track08.wav` next to the `DATA` folder.
Cutscenes, multiplayer, action replay, crush damage and Pratcam are unavailable.
For speed, try *256×160* rendering and *Balanced* frameskip under Emulator
Options.

### GTA Vice City (gtavc-go)

**Tap MENU** opens the game's menu; **hold MENU** opens the Retro-Go game menu.
**Tap OPTION** switches weapons; **hold OPTION** opens Retro-Go options. In-game
options control resolution, draw distance, HUD and radio; Retro-Go options
provide scaling, volume and frameskip. Saves are progression checkpoints (not
frozen frames): native Continue and Retro-Go save slots both work — keep using
the same launcher entry for consistent slots.

### OutRun (cannonball)

| Button | Action |
| --- | --- |
| D-pad left/right | Steer |
| D-pad up/down | Navigate menus |
| **A** / **B** | Accelerate / brake |
| **X** / **Y** | Shift high gear / low gear |
| **SELECT** | Insert coin |
| **START** | Begin race / music select |
| MENU / OPTION | Retro-Go system menu / emulator options |

### Celeste

| Button | Action |
| --- | --- |
| D-pad | Move |
| **A** | Jump |
| **B** | Dash |
| **START** | Pause |
| MENU | Retro-Go game menu |

### OpenTyrian

| Button | In menus | In game |
| --- | --- | --- |
| D-pad | Navigate / move cursor | Ship movement |
| **A** | Confirm | Fire primary weapon |
| **B** | Back / cancel | Rear weapon mode |
| **START** / **X** or **L** | — | Left sidekick |
| **SELECT** / **Y** or **R** | — | Right sidekick |
| Short MENU / hold MENU | → Retro-Go menu | In-game setup/pause / Retro-Go game menu |
| Short OPTION / hold OPTION | → Retro-Go options | Pause / Retro-Go options (speed, audio, cheats) |

Tip: enable *Sidekicks: Link to A* in the options if your device lacks dedicated
sidekick buttons.

## 12. DOOM (prboom-go)

| Button | Action |
| --- | --- |
| D-pad | Move / turn; navigate menus |
| **A** | Fire (confirm/enter in menus) |
| **B** | Run / strafe modifier (backspace in menus) |
| **START** | Use (open doors/switches) |
| **SELECT** | Weapon change |
| MENU | DOOM menu (Esc) |
| OPTION | Automap |

- Retro-Go savestates are not implemented for DOOM: holding MENU (START+SELECT) opens the Retro-Go menu, but Save & Continue/Load there only shows “Not implemented — please use the in-game menu” (prboom-go/main/main.c:493-503).
- DOOM savegame works: tap MENU (START+SELECT) briefly — that sends Esc and opens the DOOM menu. Go to SAVE GAME, pick one of the 8 slots with ↑/↓, press A. It saves immediately with an auto-generated name (no text entry) and shows “Game saved!”. Loading works the same way via LOAD GAME in that menu.
- Files are written to /sd/retro-go/saves/doom/sav<mission>-<slot>.dsg on the SD card.
- Caveat: tap vs hold matters — holding MENU for ~0.5 s opens the Retro-Go menu instead of (or on top of) the DOOM menu. A quick tap gives you the DOOM menu. Quicksave (F2/F3) isn't mapped to the gamepad, so always use the menu.

## 13. MP3 player

| Button | Action |
| --- | --- |
| **A** | Pause / resume |
| **B** | Toggle repeat |
| **X** | Toggle random play |
| **Y** | Open file picker |
| D-pad up/down | Previous / next track |
| D-pad left/right | Seek −5 s / +5 s |
| MENU | Menu (Resume / Options / About / Quit to launcher) |

> MP3 files live in `/sd/music/` (and on USB sticks when plugged in) and are
> picked from the playlist/file picker.

## 14. USB accessories

On devices with a USB host port (Martendo32 Black Edition), USB HID gamepads
(also several via a hub), keyboards and mice as well as USB sticks are
recognized automatically — plug in and play. In most emulators a USB gamepad
simply mirrors or extends the handheld controls; the Amiga and C64 emulators use
USB keyboards/mice natively as described in their sections above.

---

Controls summarized from each port's in-repo documentation (README/CONTROLS
files). If a game does not respond to the stick/buttons, check its joystick port
and control mapping under *Options → Controls* in the in-game Retro-Go menu.
