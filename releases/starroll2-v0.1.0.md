First release of Star Roll 2, a native recompilation of Mario Party 2 (N64) as Nintendo Switch homebrew, built on n64hub's [Mario Party 2: Recompiled](https://github.com/n64hub/mario-party-2-recomp). It follows [Star Roll](https://github.com/Yirr777/StarRoll-NX) (Mario Party) and has the same Switch features.

**You need your own copy of the game.** This release contains no ROM and no game data: the game is read from your ROM.

## Features

- **Native resolution in each mode:** 720p handheld, 1080p docked, in 16:9 widescreen, also when you dock or undock while playing.
- **A steady 30 fps** (the game's own rate) by default: Framerate Auto picks the steadiest rate for the dock, the charger or the battery. 60 fps interpolation is optional (Framerate: Display).
- **Nintendo Switch Online's N64 layout:** Pro Controller, Joy-Con in pairs or held sideways, and the original GameCube controller through Nintendo's adapter, with its rumble.
- **Button prompts follow the controller of the player whose turn it is:** Switch buttons, or a GameCube controller's when that player holds one. They change in the messages, the board's menus, the minigame instructions, the pictures of the controller and the buttons on 3D models.
- **A menu made for the Switch:** press **−** to pause the game and open it: Continue, Connect Controllers, Options and Quit Game. It is in the game's red, and in the game's language. In Options, L and R change tabs, X puts an option back to its default, and the buttons show as a Switch controller's.
- **Up to four players**, also in handheld mode. The system's controller screen opens when controllers change, or from Controls > Connect Controllers.
- **German, French, Spanish and Italian** from the European ROM placed beside the North American one, with their letters with accents. Language: Auto follows the console.
- **Power profiles like sys-clk's:** in handheld the GPU runs at 460.8 MHz on the battery and 768 MHz on a charger. Turn this off in Graphics > Faster GPU in Handheld.
- **HD texture packs** in RT64's format in `sd:/switch/starroll2/textures/` (docked only by default).
- **Fast-forward** for the computer players' turns: hold the right stick's button. **Skip Intro** goes straight to the title.
- **Video capture** from the HOME menu forwarder, save backups, logs of the last runs, and a check for new releases on GitHub.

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
