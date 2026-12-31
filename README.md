# rayman3-pc-sdl

A portable engine for **Rayman 3: Hoodlum Havoc** (PC, 2003), built from the decompiled source of
[rayman3-pc-decomp](https://github.com/Torisutan/rayman3-pc-decomp). It builds with current compilers and replaces DirectX, Bink and the rest of the
old Windows parts with SDL3, FFmpeg and own renderers. The original engine structure (modules, names, data structures, coding style) is kept.

You need your own copy of the game. This repository contains no game data and no executables.

<!-- screenshots: tools/screenshots.py -->
| | | |
|---|---|---|
| <img src="docs/screenshots/fairy-council.jpg" width="270" alt="The Fairy Council"> | <img src="docs/screenshots/clearleaf-forest.jpg" width="270" alt="Clearleaf Forest"> | <img src="docs/screenshots/knaaren-desert.jpg" width="270" alt="The Desert of the Knaaren"> |
| <img src="docs/screenshots/bog-of-murk.jpg" width="270" alt="The Bog of Murk"> | <img src="docs/screenshots/hoodlum-headquarters.jpg" width="270" alt="Hoodlum Headquarters"> | <img src="docs/screenshots/tower.jpg" width="270" alt="The Tower of the Leptys"> |
<!-- /screenshots -->

## Status

Work in progress: there is no release yet. The game runs on Windows (32 bits) and, in tests, on Linux (32 bits).

**Done:**

- Builds with current MSVC, clang and gcc; the CD check is gone
- Draws what the original draws: in the recorded test sessions every picture makes the same Direct3D calls as the original program
- Arithmetic without the old floating-point unit, with the results of the original bit for bit
- Renderers of its own: Vulkan 1.3 (the default) and OpenGL 3.3, compared with Direct3D 8 in all 61 levels; where one cannot begin the next takes its
  place. `Renderer=Vulkan`, `OpenGL3` or, on Windows, `Direct3D8` in `Ubi.ini` chooses, Alt+F11 changes it in the game
- Window, keyboard, mouse, gamepads with vibration, files and sound through SDL3
- Gamepads have the layout of the original Xbox release: A jump, X fist, B life bar and grimace, Y look, LT roll, RT lock on, right stick camera; in the menu A enters, B goes back
- Videos through FFmpeg, without `binkw32.dll`
- Settings and saved games in the user's folder; no setup program needed
- Crashes and other bugs of the original fixed on the way: [docs/BUGS.md](docs/BUGS.md)

**In work:**

- Linux: every level is being compared with the Windows build
- JPEG, PNG and MPEG decoders from current libraries; the old MPEG decoder has to go before a first release

**Next:** a release, 64-bit, ARM, widescreen, high frame rates.

Little of it has been played by hand so far; most is tested by programs. Plan, findings and state: [docs/PLAN.md](docs/PLAN.md), renderer:
[docs/RENDERER.md](docs/RENDERER.md), current work and counts: [docs/LOOP.md](docs/LOOP.md), errors of the decompilation:
[docs/DECOMP_ERRORS.md](docs/DECOMP_ERRORS.md).

## Building

Not yet possible with current tools alone: four old libraries (JPEG, PNG, zlib, MPEG) are fetched and prepared by `tools/ref/libs.py`, which also builds
them as in the original and so needs Visual C++ 6.0 SP5 with the Processor Pack, the DirectX 8 SDK and a clone of the decompilation. `local.json` (see
`local.json.example`) names them and the installed game.

- **Windows:** Visual Studio 2022 or later with the C++ x86 tools and its vcpkg, Python 3, the Vulkan SDK for the Vulkan renderer. `python -I tools/ref/libs.py`,
  then `python -I tools/build.py` gives `build/msvc/Rayman3.exe`.
- **Linux:** `build/ref/lib` from Windows, then `python3 -I tools/build.py`; what it needs stands at its top.

`RAYMAN3_GAME_DIR` names the folder of the installed game, `RAYMAN3_USER_DIR` one folder for settings and saved games.

The other tools, for comparing with the original and for tests: [docs/TOOLS.md](docs/TOOLS.md).

## Legal

Rayman is a trademark of Ubisoft. The screenshots show the original game's artwork, which belongs to Ubisoft. This project is not affiliated with or endorsed by Ubisoft.

The videos are read with [FFmpeg](https://ffmpeg.org) (LGPL 2.1 or later, built from its own source by `ports/ffmpeg` without its GPL parts).
