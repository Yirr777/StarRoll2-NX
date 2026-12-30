A fix release of Star Roll 2, a native recompilation of Mario Party 2 (N64) as Nintendo Switch homebrew.

**You need your own copy of the game.** This release contains no ROM and no game data: the game is read from your ROM.

## Fixed

- **Player 1 on the console and on a controller in port 1** (the Joy-Con on the console in handheld mode and a GameCube controller on the adapter, say): the button pictures and the rumble now follow whichever of the two player 1 used last. Until now the pictures were always the Joy-Con's, and both shook.

## Update

Replace `sd:/switch/starroll2/starroll2.nro` with the one in `StarRoll2-switch.zip`, or extract the whole zip to the root of your SD card. Your settings and saves are kept. The forwarder (`StarRoll2-forwarder.nsp`) needs no update, but the new one shows version 0.1.1 in the HOME menu.

## Install

1. Extract `StarRoll2-switch.zip` to the root of your SD card (this creates `sd:/switch/starroll2/`).
2. Copy your *Mario Party 2* (USA) ROM there, beside `starroll2.nro` (.z64, .n64 or .v64, any name; SHA-1 of the .z64: `166eda1c05670d337e2c3f15a5db528ae1e5d6e3`). For the other languages, add *Mario Party 2 (Europe) (En,Fr,De,Es,It)* beside it.
3. Hold **R** while opening any installed game to open the Homebrew Menu in title mode, then start Star Roll 2. It will not run from the Album.

**HOME menu icon (optional):** install `StarRoll2-forwarder.nsp` with DBI or Goldleaf (needs up-to-date sigpatches). It starts the game with full memory, without holding R, and allows video capture.

## Known problems

- The first time a scene appears it can stutter for a moment while its shaders compile. They are kept on the SD card, so it happens once.
- No screenshot or recording notice shows on screen, though both are saved to the Album.
- The settings menu takes a moment to draw a tab when switching with L and R.
- Rewind and save states, which the PC version has, are not on Switch.

## Reporting bugs

Include `sd:/switch/starroll2/log.txt` and the newest file in `sd:/atmosphere/crash_reports/`.

## Credits

Built on [Mario Party 2: Recompiled](https://github.com/n64hub/mario-party-2-recomp) by n64hub, with [N64Recomp](https://github.com/N64Recomp/N64Recomp), [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime), [RT64](https://github.com/rt64/rt64) and Mesa's NVK driver for Switch. See the README for the full list and licenses.

Controller pictures based on "Switch Button Icons and Controls" and "GameCube Button Icons and Controls" by [Zacksly](https://zacksly.itch.io) ([CC BY 3.0](https://creativecommons.org/licenses/by/3.0/)), modified.

Mario Party is a trademark of Nintendo. This project is not affiliated with Nintendo or with n64hub.
