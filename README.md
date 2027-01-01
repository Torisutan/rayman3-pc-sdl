# rayman3-pc-sdl

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

A portable engine for **Rayman 3: Hoodlum Havoc** (PC, 2003), built from the decompiled source of
[rayman3-pc-decomp](https://github.com/Torisutan/rayman3-pc-decomp). It builds with current compilers and replaces DirectX, Bink and the rest of the
old Windows parts with SDL3, FFmpeg and own renderers. The original engine structure (modules, names, data structures, coding style) is kept.

You need your own copy of the game. This repository and its downloads contain no game data.

<!-- screenshots: tools/screenshots.py -->
| | | |
|---|---|---|
| <img src="docs/screenshots/fairy-council.jpg" width="270" alt="The Fairy Council"> | <img src="docs/screenshots/clearleaf-forest.jpg" width="270" alt="Clearleaf Forest"> | <img src="docs/screenshots/knaaren-desert.jpg" width="270" alt="The Desert of the Knaaren"> |
| <img src="docs/screenshots/bog-of-murk.jpg" width="270" alt="The Bog of Murk"> | <img src="docs/screenshots/hoodlum-headquarters.jpg" width="270" alt="Hoodlum Headquarters"> | <img src="docs/screenshots/tower.jpg" width="270" alt="The Tower of the Leptys"> |
<!-- /screenshots -->

## Status

The newest release is [v0.1.3](https://github.com/Torisutan/rayman3-pc-sdl/releases/latest), 64 and 32 bits, for Windows and Linux (x86 and 64-bit ARM). Most of it was tested by
programs, little by hand, and nobody has played it through yet: reports are welcome.

## Download

From the [releases](https://github.com/Torisutan/rayman3-pc-sdl/releases/latest); the game asks once for the folder of your installed game (GOG release), which is only read.

- **Windows 10 or later:** `rayman3-pc-sdl-v...-win64.zip` (`win32.zip` for a 32-bit Windows), unpack it into a folder of its own and start `Rayman3.exe`.
- **Linux:** `rayman3-pc-sdl-...-x86_64.AppImage` (make it executable), or the folder `...-linux-x86_64.tar.xz` (start `AppRun`), or the `.deb` (`amd64`, Ubuntu 26.04
  or later). They need glibc 2.35 or newer. The same with `i686` and `i386` are 32-bit programs, which need the 32-bit glibc, graphics driver and window and audio
  libraries of the system; with `aarch64` and `arm64` they are for 64-bit ARM, such as a Raspberry Pi with a 64-bit system.
- **RecompLauncher:** every download carries the file it needs (`recomplauncher.json`): it asks for your installed game folder (the one that holds `Gamedatabin`), sets the
  renderer, and keeps settings and saved games in its own folder for the game. Until the game is listed there: unpack the download, then in the launcher Settings > Developers,
  turn on Developer tools, "Add a build", and pick that folder.

**Done:**

- Builds with current MSVC, clang and gcc; the CD check is gone
- Draws what the original draws: in the recorded test sessions every picture makes the same Direct3D calls as the original program
- Arithmetic without the old floating-point unit, with the results of the original bit for bit
- Renderers of its own: Vulkan 1.3 (the default) and OpenGL 3.3, compared with Direct3D 8 in all 61 levels; where one cannot begin the next takes its
  place. The options of the game choose it, page Video, and Alt+F11 changes it at any time
- Full screen, size of the picture and renderer in the options of the game, page Video; a new player starts in full screen, in the size of the desktop
- Window, keyboard, mouse, gamepads with vibration, files and sound through SDL3
- Gamepads have the layout of the original Xbox release: A jump, X fist, B life bar and grimace, Y look, LT roll, RT lock on, right stick camera; in the menu A enters, B goes back
- Videos through FFmpeg, without `binkw32.dll`
- Settings and saved games in the user's folder; no setup program needed
- Crashes and other bugs of the original fixed on the way: [docs/BUGS.md](docs/BUGS.md)

- 64 bits: the programs for Linux x86_64, Windows x64 and 64-bit ARM (Linux) show the same pictures as the 32-bit ones in all 61 levels

- Widescreen: menus and texts keep their shape in the middle, score and life bar stand at the edges ([docs/DEVIATIONS.md](docs/DEVIATIONS.md))
- Fast monitors: as many pictures a second as the monitor shows, up to 209, at the same speed of the game

Little of it has been played by hand so far; most is tested by programs. State in short: [docs/HANDOFF.md](docs/HANDOFF.md), plan and findings: [docs/PLAN.md](docs/PLAN.md), renderer:
[docs/RENDERER.md](docs/RENDERER.md), current work and counts: [docs/LOOP.md](docs/LOOP.md), errors of the decompilation:
[docs/DECOMP_ERRORS.md](docs/DECOMP_ERRORS.md).

## Building

- **Windows:** Visual Studio 2022 or later with the C++ x86 tools and its vcpkg, Python 3, the Vulkan SDK for the Vulkan renderer.
  `python -I tools/build.py` gives `build/msvc/Rayman3.exe`. The Direct3D 8 renderer is only in it if `local.json` (see `local.json.example`) names the
  folders with the libraries of the DirectX 8 SDK and with `d3dx8.lib` of 8.1; nothing else needs them.
- **Linux:** `python3 -I tools/build.py`; what it needs stands at its top.

`RAYMAN3_GAME_DIR` names the folder of the installed game, `RAYMAN3_USER_DIR` one folder for settings and saved games.

The other tools, for comparing with the original and for tests: [docs/TOOLS.md](docs/TOOLS.md).

## Legal

Rayman is a trademark of Ubisoft. The screenshots show the original game's artwork, which belongs to Ubisoft. This project is not affiliated with or endorsed by Ubisoft.

The videos are read with [FFmpeg](https://ffmpeg.org) (LGPL 2.1 or later, built from its own source by `ports/ffmpeg` without its GPL parts).

Photos in JPEG format go through [libjpeg-turbo](https://libjpeg-turbo.org). This software is based in part on the work of the Independent JPEG Group.
