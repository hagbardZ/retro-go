# Martendo32 – Spielen

Steuerung und Spielanleitung für jeden Emulator und jedes Spiel auf dem
Martendo32 (Retro-Go). Diese Anleitung behandelt das **Spielen** —
Tastenbelegung, In-Game-Menüs, Spielstände und Sonderfunktionen. Sie behandelt
bewusst **keine** Installation oder Firmware-Updates.

- [1. Die Tasten](#1-die-tasten)
- [2. Launcher](#2-launcher)
- [3. Das In-Game-Menü von Retro-Go](#3-das-in-game-menü-von-retro-go)
- [4. Konsolen-Systeme](#4-konsolen-systeme)
- [5. Commodore 64 (frodo)](#5-commodore-64-frodo)
- [6. Commodore Amiga (amiga-go)](#6-commodore-amiga-amiga-go)
- [7. MSX (fmsx)](#7-msx-fmsx)
- [8. PlayStation (pcsx_rearmed)](#8-playstation-pcsx_rearmed)
- [9. 3D-Spiele: Quake, Quake II, Duke Nukem 3D, Tomb Raider, Minecraft (ClassiCube), ThumbyCraft](#9-3d-spiele)
- [10. Nintendo 64: Super Mario 64 & Mario Kart 64](#10-nintendo-64)
- [11. Rennen & Action: Carmageddon, GTA Vice City, OutRun, Celeste, OpenTyrian](#11-renn--actionspiele)
- [12. DOOM](#12-doom-prboom-go)
- [13. MP3-Player](#13-mp3-player)
- [14. USB-Zubehör](#14-usb-zubehör)

## 1. Die Tasten

Der Martendo32 hat ein Steuerkreuz, die Face-Tasten **A**, **B**, **X**, **Y**,
die Schulter-Tasten **L**/**R**, **START** und **SELECT**. Eigene
MENU-/OPTION-Tasten gibt es nicht — sie sind **Tastenkombinationen**:

| Kombination | Bedeutung |
| --- | --- |
| **START** + **SELECT** gleichzeitig halten | **MENU** — im Launcher: *About* (Info); im Spiel: Retro-Go-Spielmenü (in Spielen mit eigenem Menü zuerst kurzes **MENU**, siehe Spielabschnitte) |
| **START** + **A** | **OPTION** — im Launcher: *Options* (Optionen); im Spiel: Retro-Go-Optionen |

> Weil MENU und OPTION Kombinationen sind, benutzen manche Spiele stattdessen
> *Halten*-Gesten (z. B. **START** halten in amiga-go und frodo). Diese sind
> unten pro Spiel dokumentiert.

## 2. Launcher

| Taste | Funktion |
| --- | --- |
| Steuerkreuz hoch/runter | Auswahl bewegen |
| Steuerkreuz links/rechts | Vorherige/nächste Seite; vorheriger/nächster Tab am Startbildschirm |
| **A** | Bestätigen / Öffnen (startet das gewählte Spiel) |
| **B** | Zurück / Abbrechen |
| **START** | Nächster Tab |
| **SELECT** | Vorheriger Tab |
| **START**+**SELECT** (MENU) | *About* (Version, Build, Zielgerät; Einstellungen zurücksetzen / Debug-Menü) |
| **START**+**A** (OPTION) | *Options* (Helligkeit, Bluetooth, Lautstärke, Themes, Sprache, Launcher-Einstellungen) |

Die Wahl eines Spieleintrags mit **A** bietet: *Resume game* (letzter
Spielstand), *New game*, *Add/Remove favorite*, *Delete save* und *Properties*
(Dateigröße, Prüfsumme, Datei löschen). Der Startbildschirm hat je ein Tab pro
System plus *Favorites* und *Recently played*.

## 3. Das In-Game-Menü von Retro-Go

Drücke im Spiel **MENU** (**START**+**SELECT**) (einige Spiele benutzen zuerst
einen kurzen MENU-Druck für ihr eigenes Menü — siehe deren Abschnitte):

| Eintrag | Funktion |
| --- | --- |
| Save & Continue | In einem von 4 Slots speichern, weiterspielen |
| Save & Quit | Speichern, dann zurück zum Launcher |
| Load game | Einen der 4 Slots laden |
| Reset | Soft-Reset (emulierter Reset-Knopf) oder Hard-Reset |
| Options | Anzeige-, Sound- und Emulator-Einstellungen des laufenden Spiels |
| About | Versions- und Systeminfo |
| Quit | Ohne Speichern zum Launcher zurück |

Unter *Options* findest du typischerweise: *Scaling* (Anpassen/Voll/Zoom),
*Filter*, *Border*, *Speed* (Zeitlupe/Schnellvorlauf in 0,5×-Schritten),
*Overclock* und *Emulator options* (Sound, Steuerung …). Einstellungen werden
pro Spiel gespeichert. Die Tastenbelegung kannst du unter *Options → Controls*
ändern.

> **Spiel hängt?** Halte MENU (**START**+**SELECT**) einige Sekunden gedrückt;
> nach der Meldung „App unresponsive…“ weiterhalten, um das Spiel zu beenden.

**Wiederherstellungsmodus:** Halte **SELECT**, während du das Gerät
einschaltest. Das Recovery-Menü bietet *Reset all settings*, *Reboot to factory*
und *Reboot to launcher*.

## 4. Konsolen-Systeme

Bei den klassischen Konsolen-Emulatoren bildet das Gamepad direkt den
Original-Controller ab. Zusatz-Tasten von Systemen mit mehr Eingaben (z. B. SNES
X/Y/L/R) sind Teil des normalen Layouts; was auf deinem Gerät fehlt, erreichst
du über Tastenkombinationen und kannst es unter *Options → Controls* im
In-Game-Menü neu belegen.

| System | Steuerung |
| --- | --- |
| NES, Game Boy, Game Boy Color, Game & Watch | Steuerkreuz, **A**, **B**, **START**, **SELECT** |
| Game Boy Advance | Steuerkreuz, **A**/**B**, **X** oder **L** = L, **Y** oder **R** = R, **START**/**SELECT** |
| SNES | Steuerkreuz, **A**/**B**/**X**/**Y**, **L**/**R**, **START**/**SELECT** |
| Master System, Game Gear | Steuerkreuz, **A** (Button 1), **B** (Button 2), **START** (Pause) |
| Mega Drive / Genesis | Steuerkreuz, **A**/**B** (+ **X** = C im 6-Button-Modus), **START**; Modus in den Emulator-Optionen wählbar |
| PC Engine | Steuerkreuz, **A**/**B** (I/II), **START**/**SELECT** (Run/Select) |
| ColecoVision | Steuerkreuz (Joystick), **A**/**B** (Feuer-Knöpfe), **START**/**SELECT**; Spiele mit Tastenfeld nutzen die vom Emulator angebotene Bildschirmsteuerung |
| Atari Lynx | Steuerkreuz, **A**/**B**, **START**/**SELECT** (Option/Pause) |
| Atari 2600 (Stella) | Steuerkreuz = Joystick, **A**/**B** = Fire, **SELECT** = Console Select, **START** = Console Reset |
| Neo Geo Pocket (Color) | Steuerkreuz, **A**/**B**, **START**/**SELECT** |

## 5. Commodore 64 (frodo)

| Handheld-Steuerung | C64-Aktion |
| --- | --- |
| Steuerkreuz | Joystick-Richtungen |
| **A** oder **B** | Joystick-Feuer |
| Kurzes **START** (Tippen, sendet beim Loslassen) | F1 |
| **SELECT** | Leerzeichen |
| **Y** oder **L** / **X** oder **R** | F1 / Leerzeichen |
| **START**+**SELECT** | RUN/STOP |
| **START**+**A** / **START**+**B** | Y / N |
| **SELECT**+**A** | Return |
| **START** 700 ms halten | Virtuelle C64-Tastatur öffnen |
| MENU / OPTION | Retro-Go-Spielmenü / Options-Menü |

Manche C64-Spiele benutzen Joystick-Port 1, andere Port 2 (Standard). Wenn der
Titelbildschirm funktioniert, das Spiel aber nicht reagiert, ändere *Joystick*
in den Emulator-Optionen. Die Tastenkombinationen haben Vorrang vor dem
Joystick-Feuer. **Virtuelle Tastatur:** START halten, bis sie erscheint;
Steuerkreuz bewegt, **A** tippt das markierte Zeichen, **B** schließt. Sie
bleibt offen und merkt sich die Cursorposition. **USB-Tastatur:**
Buchstaben/Zahlen/ Satzzeichen tippen (Shift wird unterstützt), Enter = Return,
Backspace = DEL/INST, Esc = RUN/STOP, Tab = CTRL, Pfeiltasten = Joystick, Ctrl =
Feuer.

## 6. Commodore Amiga (amiga-go)

| Steuerung | Funktion |
| --- | --- |
| Steuerkreuz / **A** / **B** | Joystick (Port 2); **X**/**Y** = zweiter Feuerknopf |
| Zweites USB-Gamepad | Spieler-2-Joystick an Port 1 (solange verbunden, tritt die Maus zurück) |
| Steuerkreuz + **L**/**R** | Amiga-Mausbewegung (Port 1); L/R = Mausknöpfe. Dieselben Richtungen speisen auch den Joystick |
| Kurzes **START**- / **SELECT**-Tippen | Return / Leerzeichen (beim Loslassen gesendet) |
| **START** 700 ms halten | Bildschirm-Tastatur öffnen |
| **SELECT** 700 ms halten | Disketten-Auswahl (Picker) öffnen |
| USB-Maus | Steuert die Amiga-Maus (relative Bewegung, linker/rechter/mittlerer Knopf) |
| USB-Tastatur | Volle native Amiga-Tastatur (Workbench und Tastatur-Software funktionieren); F1–F10, Cursortasten, Caps Lock, Delete, Help und Nummernblock abgebildet; F12 öffnet das Retro-Go-Spielmenü |

### Bildschirm-Tastatur

Für den Einsatz ohne USB-Tastatur (funktioniert auch mit angeschlossener).
Öffnen mit START halten oder über *Options → Virtual keyboard*:

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Cursor bewegen |
| **A** | Markiertes Zeichen tippen / markierte F-Taste senden |
| **Y** | Shift-Ebene umschalten (Großbuchstaben und Symbole) |
| **X** | Backspace (DEL) |
| **START** / **SELECT** | Return / Leerzeichen |
| **B** | Tastatur schließen |

Die sechs Reihen enthalten Ziffern, QWERTY-Buchstaben, `;` `,` `.` `/`, eine
Symbolreihe (``` - = [ ] \ ' \`` ```), deren versetzte Zeichen auf der
Shift-Ebene und eine untere Reihe mit zehn **F**-Feldern — von links nach rechts
senden diese **F1–F10**. Ctrl, die Amiga-Tasten, Help, Cursortasten und
Nummernblock gibt es nur auf einer angeschlossenen USB-Tastatur.

### Disketten wechseln

SELECT 700 ms halten (oder über *Options → Disk 1 / Eject disk*). Im Picker:
Hoch/Runter navigieren (halten = wiederholen), Links/Rechts seitenweise (±10),
**A** legt das markierte ADF/RP9-Image ein, **B** bricht ab. Der laufende Amiga
erkennt gewechselte Disketten beim nächsten Zugriff (z. B. wenn ein Spiel oder
die Workbench nach der nächsten Diskette fragt).

## 7. MSX (fmsx)

Die Gamepad-Tasten bilden MSX-Joystick/Steuerung ab; Spiele, die die
MSX-Tastatur brauchen, nutzen die Tastatursteuerung über die Emulator-Optionen
und die Steuerungsbelegung (*Options → Controls* im In-Game-Menü). **START** und
**SELECT** entsprechen den MSX-Äquivalenten, wo die Software sie benutzt.

## 8. PlayStation (pcsx_rearmed)

| Retro-Go-Eingabe | PlayStation-Eingabe |
| --- | --- |
| Steuerkreuz | Steuerkreuz |
| **A** / **B** | Kreis / Kreuz |
| **X** / **Y** | Dreieck / Quadrat |
| **L** / **R** | L1 / R1 |
| **START** / **SELECT** | Start / Select |
| MENU / OPTION | Retro-Go-Spielmenü / Options-Menü |

Hinweise: L2/R2 und Analog-Sticks werden von der aktuellen Belegung nicht
abgebildet — Spiele, die sie brauchen, sind möglicherweise nicht voll spielbar.
Es gibt eine gemeinsame 128-KiB-Speicherkarte in Slot 1 für alle Spiele
(In-Game-Saves) sowie normale Retro-Go-Spielstände. Für Sound gibt es die
Einstellungen *Fast* und *Accurate*; CPU-Takt- Multiplikator und Frameskip
können in anspruchsvollen Szenen Genauigkeit gegen Geschwindigkeit tauschen.

## 9. 3D-Spiele

### Quake

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Laufen und Drehen; native Menüs bedienen |
| **A** | Feuern; Bestätigen/Ja in Menüs |
| **B** | Springen / hochschwimmen; Zurück/Nein in Menüs |
| **X** / **START** (halten) | Runterschwimmen |
| **Y** / **SELECT** | Nächste Waffe |
| **L**/**R** | Seitwärts laufen (Strafe) |
| Kurzes MENU / MENU 500 ms halten | Quake-Menü / Retro-Go-Spielmenü |
| OPTION 500 ms halten | Retro-Go-Optionsmenü |

### Quake II

| Taste | Aktion |
| --- | --- |
| Steuerkreuz hoch/runter | Vorwärts / rückwärts laufen |
| Steuerkreuz links/rechts | Links / rechts drehen |
| **A** | Feuern |
| **B** | Springen |
| **X** (halten) | Ducken |
| **Y** | Gewähltes Inventar-Item benutzen |
| **L**/**R** | Seitwärts links / rechts |
| **START** / **SELECT** | Nächstes Inventar-Item / nächste Waffe |
| Kurzes MENU / MENU 500 ms halten | Quake-II-Menü / Retro-Go-Spielmenü |
| OPTION (falls vorhanden) | Retro-Go-Optionen |

In Quake-II-Menüs: Steuerkreuz navigiert, **A** bestätigt (auch die
Quit-Abfrage, dann zurück zum Launcher), **B** geht zurück.

### Duke Nukem 3D

| Taste | Aktion |
| --- | --- |
| Steuerkreuz hoch/runter/links/rechts | Vorwärts/rückwärts laufen, links/rechts drehen |
| **A** | Waffe feuern |
| **B** | Springen / runterschwimmen / runterfliegen |
| **X** (oder OPTION) | Ducken / hochschwimmen / hochfliegen |
| **Y** | Jetpack umschalten |
| **L**/**R** | Seitwärts links / rechts |
| **SELECT** | Waffe wechseln |
| **START** (kurzes Tippen) | Benutzen / Öffnen / Schalter umlegen |
| MENU | Spielmenü umschalten |

**Shift-Modus (START 500 ms halten):** Die Bewegung läuft während des
anfänglichen Haltens weiter, dann werden die Tasten zu Hotkeys (eine „Hotkey
Active“-Meldung erscheint): START+Hoch Inventar-Item benutzen; START+Runter
Jetpack umschalten; START+Links/Rechts vorheriges/nächstes Inventar-Item;
START+B nach unten schauen; START+X/OPTION nach oben schauen. Das Spiel hat
außerdem ein Cheat- und Warp-Menü (Gottmodus, alle Items/Waffen, No-Clip,
Episode-/Level-Warp — Level mit Steuerkreuz links/rechts durchblättern, Warp mit
**A**).

### Tomb Raider (OpenLara)

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Laufen / Drehen (Spiel-Standard) |
| **A** / **B** | Aktions-Tasten (Springen/Greifen usw. nach Spiel-Standard) |
| **X** oder **SELECT** | Ducken |
| **Y** oder **START** | Waffe ziehen / wegstecken |
| **L** / **R** | Schulter-Aktionen (Schritt/Seitwärts) |
| MENU | Inventar / Passport |
| OPTION | Rolle |

Speichern: Öffne den Passport (Inventar) — Seite 0 *SAVE PROGRESS*, Seite 1
*LOAD PROGRESS*, Seite 2 *EXIT TO TITLE*. Spielstände werden automatisch
verwaltet.

### Minecraft Classic (ClassiCube)

Normalmodus (START wirkt als Modifikator für Schauen/Seitwärts):

| Taste | Aktion |
| --- | --- |
| Steuerkreuz hoch/runter | Vorwärts / rückwärts laufen |
| Steuerkreuz links/rechts | Links / rechts drehen |
| **B** | Springen |
| **A** | Block bauen oder abbauen (je nach Modus) |
| **OPTION** | Bau-/Abbaumodus umschalten |
| **R** / **L** | Abbauen (Linksklick-Shortcut) / Block setzen (Rechtsklick-Shortcut) |
| **SELECT** | Block-Inventar öffnen/schließen |
| **START** tippen | Aktiven Hotbar-Slot wechseln |
| MENU | Spiel-Pausemenü |

START als Modifikator halten: START+Steuerkreuz hoch/runter rauf/runterschauen;
START+Steuerkreuz links/rechts seitwärts laufen; START+A Hotbar-Slot wechseln;
START+B Kameraperspektive wechseln (Ego-/Drittperson). In Menüs: Steuerkreuz
navigiert, **A** bestätigt, **B** geht zurück/schließt.

### ThumbyCraft

Minecraft-artiges Voxel-Spiel (Überleben & Kreativ) mit Echtzeit-3D-Raycaster:
prozedurale Welten in 8 Biomen, Abbauen, Bauen, Handwerk, Öfen, Kisten,
Monster, Tag/Nacht-Zyklus, Redstone-Mechaniken (TNT, Kolben, Türen, Leitern,
Hebel, Druckplatten) und eingebaute synthetisierte Musik.
Eigenständig — keine ROMs oder Asset-Dateien nötig. Damit es im Launcher
erscheint, lege eine (leere) `ThumbyCraft.sh` in `/sd/roms/thumbycraft/` auf
der SD-Karte an. Wähle am Titelbildschirm mit dem Steuerkreuz **Neue Welt**
oder einen der 4 Speicherplätze und drücke **A**. Welten und Einstellungen
werden automatisch unter `/sd/retro-go/saves/thumbycraft/` gespeichert.

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Schauen / Laufen (je nach Steuerungsschema) |
| **A** | Aktion / Bestätigen (abbauen, angreifen, interagieren; in manchen Schemata Springen) |
| **B** | Sekundäraktion / Zurück |
| **SELECT** oder **L** | Linke Schulter |
| **START** oder **R** | Rechte Schulter |
| MENÜ (tippen) | Eigenes Spielmenü öffnen/schließen (Inventar, Handwerk, Steuerung, Speichern/Laden, Optionen) |
| MENÜ + **SELECT**/**START** halten | Hotbar-Slot wechseln |
| MENÜ + **A** halten | Flugmodus umschalten (nur Kreativmodus) |
| OPTION | Retro-Go-Systemmenü |

Sechs Steuerungsschemata (jederzeit unter *Menü → Steuerung* umschaltbar,
Auswahl wird gespeichert): **Classic** (Schultern laufen, Steuerkreuz schaut),
**Classic flip** (Schultern vertauscht), **Walk + strafe** und **Walk + turn**
(Steuerkreuz bewegt, Schulter halten zum Schauen), **Console + turn** und
**Console + strafe** (**B** schaut, **A** springt, Schultern setzen/abbrechen
Blöcke).

Speichern erfolgt nur über das Spielmenü (*Welt speichern* / *Welt laden*,
4 Plätze — Retro-Go-Speicherstände werden nicht verwendet); Autospeichern
(Aus / 60 s / Leerlauf / Ereignis) ist dort einstellbar. Einstellungen
(Steuerungsschema, Y invertieren, FPS-Anzeige, Render-Optionen, Musik,
Lautstärke und Autospeichern) bleiben beim Schließen des Menüs gespeichert.

## 10. Nintendo 64

### Super Mario 64

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Laufen (Stick) / Menüs bedienen |
| **A** | A-Knopf (Springen) |
| **B** | B-Knopf (Schlagen / Greifen) |
| **SELECT** | Z-Trigger (Ducken) |
| **START** | Start (Pause) |
| MENU / OPTION | Retro-Go-Spielmenü / Options-Menü |

### Mario Kart 64

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Lenken / Menüs bedienen |
| **A** | Beschleunigen / Bestätigen |
| **B** | Bremsen, Rückwärts / Abbrechen |
| **X** oder **L** | Item benutzen (Z) |
| **R** | Hüpfen / Driften |
| **Y** | Nach hinten schauen (C-Hoch) |
| **SELECT** | Renn-HUD wechseln (C-Rechts) |
| **START** | Pause / Start |
| MENU / OPTION | Retro-Go-Spielmenü / Options-Menü |

Das Gameplay rendert mit 160×120 (Menüs/HUD mit 320×240, wo aktiviert); lass die
Asset-Extraktion beim ersten Start fertig laufen.

## 11. Renn- & Actionspiele

### Carmageddon (carma-go)

| Taste | Im Rennen |
| --- | --- |
| Steuerkreuz links/rechts | Lenken |
| Steuerkreuz hoch/runter | Reparieren / Bergung |
| **A** | Beschleunigen |
| **B** | Bremsen oder Rückwärts |
| **SELECT** oder **X** | Handbremse |
| **START** | Verfolger-Distanz und Cockpit wechseln (wo verfügbar) |
| MENU tippen / MENU halten | Rennen pausieren / Retro-Go-Spielmenü |
| OPTION | Retro-Go-Optionen |
| **Y** | Karte |
| **L**/**R** | Verfolgercamera umkreisen |

In Menüs: Steuerkreuz navigiert, **A** oder START bestätigt, MENU tippen geht
zurück. Nutze das Spiel-eigene Speichermenü für benannte Karriere-Spielstände;
Retro-Go Save & Continue/Quit sichern den Karriere-Checkpoint vom Rennstart.
Optionaler Soundtrack: `MUSIC/Track02.wav` … `Track08.wav` neben dem
`DATA`-Ordner. Zwischensequenzen, Multiplayer, Action Replay, Crush Damage und
Pratcam sind nicht verfügbar. Für Geschwindigkeit: Rendern mit *256×160* und
Frameskip *Balanced* in den Emulator-Optionen.

### GTA Vice City (gtavc-go)

**MENU tippen** öffnet das Spielmenü; **MENU halten** öffnet das
Retro-Go-Spielmenü. **OPTION tippen** wechselt die Waffe; **OPTION halten**
öffnet die Retro-Go-Optionen. Die Spiel-Optionen steuern Auflösung, Sichtweite,
HUD und Radio; die Retro-Go-Optionen bieten Skalierung, Lautstärke und
Frameskip. Spielstände sind Fortschritts-Checkpoints (keine eingefrorenen
Frames): Nativer Continue und Retro-Go-Slots funktionieren — nutze für
konsistente Slots immer denselben Launcher-Eintrag.

### OutRun (cannonball)

| Taste | Aktion |
| --- | --- |
| Steuerkreuz links/rechts | Lenken |
| Steuerkreuz hoch/runter | Menüs bedienen |
| **A** / **B** | Beschleunigen / Bremsen |
| **X** / **Y** | Hoher Gang / niedriger Gang |
| **SELECT** | Münze einwerfen |
| **START** | Rennen beginnen / Musikwahl |
| MENU / OPTION | Retro-Go-Systemmenü / Emulator-Optionen |

### Celeste

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Laufen |
| **A** | Springen |
| **B** | Dash |
| **START** | Pause |
| MENU | Retro-Go-Spielmenü |

### OpenTyrian

| Taste | In Menüs | Im Spiel |
| --- | --- | --- |
| Steuerkreuz | Menüs bedienen / Cursor bewegen | Schiff bewegen |
| **A** | Bestätigen | Primärwaffe feuern |
| **B** | Zurück / Abbrechen | Heckwaffen-Modus |
| **START** / **X** oder **L** | — | Linker Sidekick |
| **SELECT** / **Y** oder **R** | — | Rechter Sidekick |
| Kurzes MENU / MENU halten | → Retro-Go-Menü | In-Game-Setup/Pause / Retro-Go-Spielmenü |
| Kurzes OPTION / OPTION halten | → Retro-Go-Optionen | Pause / Retro-Go-Optionen (Speed, Audio, Cheats) |

Tipp: Aktiviere *Sidekicks: Link to A* in den Optionen, wenn deinem Gerät
Sidekick-Tasten fehlen.

## 12. DOOM (prboom-go)

| Taste | Aktion |
| --- | --- |
| Steuerkreuz | Laufen / Drehen; Menüs bedienen |
| **A** | Feuern (Bestätigen/Enter in Menüs) |
| **B** | Rennen / Strafe-Modifikator (Backspace in Menüs) |
| **START** | Benutzen (Türen/Schalter öffnen) |
| **SELECT** | Waffenwechsel |
| MENU | DOOM-Menü (Esc) |
| OPTION | Automap |

> **Retro-Go-Savestates sind für DOOM nicht implementiert:** Halte MENU (START+SELECT) gedrückt, öffnet sich das Retro-Go-Menü. Dort zeigt „Speichern & Fortsetzen“/„Laden“ nur „Nicht implementiert — bitte das Ingame-Menü verwenden“ (prboom-go/main/main.c:493–503). Das Speichern/Laden über das Spiel selbst funktioniert: Tippe kurz auf MENU (START+SELECT) — dadurch wird Esc gesendet und das DOOM-Menü geöffnet. Wähle im DOOM-Menü SPEICHERN, wähle mit ↑/↓ einen der 8 Slots und drücke A. Der Spielstand wird sofort mit automatisch generiertem Namen gespeichert (keine Texteingabe); es erscheint „Game saved!“. Laden funktioniert genauso über LADEN im DOOM-Menü. Die Dateien werden auf der SD-Karte unter `/sd/retro-go/saves/doom/sav<Mission>-<Slot>.dsg` abgelegt. Wichtig: Tippen statt Halten — hältst du MENU etwa 0,5 s gedrückt, öffnet sich das Retro-Go-Menü (oder liegt darüber). Ein kurzes Tippen öffnet das DOOM-Menü. Quick Save (F2/F3) ist dem Gamepad nicht zugewiesen; verwende deshalb immer das DOOM-Menü.

## 13. MP3-Player

| Taste | Aktion |
| --- | --- |
| **A** | Pause / Fortsetzen |
| **B** | Wiederholung umschalten |
| **X** | Zufallswiedergabe umschalten |
| **Y** | Dateiauswahl öffnen |
| Steuerkreuz hoch/runter | Vorheriger / nächster Titel |
| Steuerkreuz links/rechts | −5 s / +5 s vorspulen |
| MENU | Menü (Resume / Options / About / Quit to launcher) |

> MP3-Dateien liegen in `/sd/music/` (und auf angeschlossenen USB-Sticks) und
> werden über die Playlist/Dateiauswahl gewählt.

## 14. USB-Zubehör

Bei Geräten mit USB-Host-Port (Martendo32 Black Edition) werden USB-HID-Gamepads
(auch mehrere über einen Hub), Tastaturen und Mäuse sowie USB-Sticks automatisch
erkannt — anschließen und losspielen. In den meisten Emulatoren spiegelt oder
erweitert ein USB-Gamepad einfach die Handheld-Steuerung; die Amiga- und
C64-Emulatoren nutzen USB-Tastaturen/ Mäuse nativ wie in ihren Abschnitten oben
beschrieben.

---

Steuerungen zusammengefasst aus der Dokumentation der einzelnen Ports im Repo
(README/CONTROLS-Dateien). Wenn ein Spiel nicht auf Stick/Tasten reagiert, prüfe
Joystick-Port und Steuerungsbelegung unter *Options → Controls* im In-Game-Menü
von Retro-Go.
