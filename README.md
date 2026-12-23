# Comix Zone for the Amiga with a Warp card

**Comix Zone** (Sega Technical Institute, 1995) from the Mega Drive on the Amiga. This port runs the
**original Mega Drive code natively on the 68060** of a Warp card: the 68000 code of the cartridge is
not emulated, only the Mega Drive hardware (the VDP picture chip, the sound, the pad) is replaced by Amiga
code.

**This is a special port for the Amiga 500 / 1200 / 3000 / 4000 with a 68060 Warp accelerator card:
Warp 560, Warp 1260, Warp 1260 Extreme or Warp 7060.** It was ported and tested on an A1200 with a
Warp 1260 (68060). The Warp's graphics card makes full speed possible: the game runs like the American
console (NTSC, 60 frames per second) on an RTG screen. In the panels with snow and water the game keeps
its speed and some pictures may be skipped.

This is a test (beta) version.

- the original game, full speed, on an RTG screen
- CD32 pad (7 buttons, with a picture of them) or USB keyboard; the game always sees a 6-button pad, so
  each of the three items has its own button
- keys: cursor keys, Z attack, X jump, C block, A / S / D items, P or Return pause; Esc asks before quitting
- a settings window (Polish or English, following the Workbench language): Paula or AHI sound, the game's
  actions with the key or button next to each, a live view of the buttons
- **bug reports from the game**: F10 saves a picture and the state of the game and opens the
  WarpReport window (e-mail, description) to send them to the game server

## Play it

The release is in [`releases/amiga`](releases/amiga): `ComixZone-<version>.zip`, also unpacked
next to it. On the Amiga: `UnZip ComixZone-<version>.zip -d Work:Games`, then put your ROM into
`ComixZone/rom` and double-click **ComixZone**. Read
[`ComixZone_en.txt`](releases/amiga/ComixZone/doc/ComixZone_en.txt) (Polish:
[`ComixZone.txt`](releases/amiga/ComixZone/doc/ComixZone.txt)),
[`Install.txt`](releases/amiga/ComixZone/doc/Install.txt) and the release history
[`ComixZone_release_en.txt`](releases/amiga/ComixZone/doc/ComixZone_release_en.txt).

**Requirements:** an Amiga with a 68060 (Warp card), at least 16 MB of free Fast RAM (about 64 MB with
sound), AmigaOS 3.2, RTG (Picasso96), `mmu.library` (MMULib by Thomas Richter); a CD32 pad or a keyboard
connected through USB (to the Warp card) - the Amiga keyboard works badly in games. Bug reports need a
TCP/IP stack.

**The ROM is not included.** You need your own dump of the cartridge **Comix Zone (USA)**,
2 097 152 bytes, SHA-1 `e8747eefdf61172be9da8787ba5be447ec73180f`, as `ComixZone/rom/comixzone.md`.
The program reads it at start; the game code is never stored in this repository or in the release.

**The sound recordings are not included.** The game plays its sounds from recordings in `sounds/`
(`index.txt` and `*.snd`); without them the game is silent.

## How it works

The 68000 code runs on the 68060 under `mmu.library`: the Mega Drive address space (2 MB ROM at
`$000000`, RAM at `$FF0000`) is mapped into the game's own MMU context, accesses to the Mega Drive
hardware fault and are handled by a fast bus error handler, the VBlank interrupt is delivered as a
task exception, and the game's main loop sleeps when it has nothing to do. The game changes colours and
scrolling in the middle of the picture from HBlank code in RAM; the port simulates these handlers in C.
The VDP picture (two planes, sprites) is drawn by a line renderer with plane caches into an 8-bit RTG
screen. Sound: the port reads the commands the 68000 sends to the game's sound driver (GEMS) and plays
recordings through Paula or AHI.

The port is built on the code of the Earthworm Jim, Gunstar Heroes, BattleTech, Streets of Rage 2,
Ranger X, Contra Hard Corps, RoboCop versus The Terminator and Urban Strike ports. The full story, the
measurements and the decisions (in Polish): [`docs/PORTING.md`](docs/PORTING.md).

## Building

- Amiga: bebbo's gcc in Docker (`amigadev/crosstools:m68k-amigaos-gcc10`):
  `port\amiga\native\build.ps1` (game), `port\amiga\launcher\build.ps1` (settings window).
- PC reference version (Musashi + SDL2, MSYS2 UCRT64): `port\pc\build.ps1`.
- Release: `sh tools/make_release.sh`.

## Licence

The port code is under the GNU GPL 2 (`COPYING`). Comix Zone (C) 1995 SEGA; Comix Zone is a trademark
of SEGA - not included.
