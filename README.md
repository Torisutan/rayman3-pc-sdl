# rayman3-pc-sdl

A portable engine for **Rayman 3: Hoodlum Havoc** (PC), built from the decompiled source of
[rayman3-pc-decomp](https://github.com/Torisutan/rayman3-pc-decomp). The original engine structure (modules, names, data
structures, coding style) is kept.

You need your own copy of the game. This repository contains no game data and no executables.

## Status

The game runs on Windows, built with a current compiler (32 bits, SDL3 for window, input and sound). In the recorded test sessions it makes the same
Direct3D calls as the original.

- Done: complete program, current compilers, SDL3, FFmpeg for the videos, a table of entry points for renderers
- Renderers: Vulkan 1.3 (the default), OpenGL 3.3 and, on Windows, Direct3D 8; where one cannot begin the next takes its place. `Renderer=Vulkan`, `OpenGL3`
  or `Direct3D8` in `Ubi.ini` chooses, Alt+F11 changes it in the game
- In work: Linux (32 bits); menus and a first level look as on Windows, the others are being tested
- Next: 64-bit

Plan, findings and state: [docs/PLAN.md](docs/PLAN.md). Current work and counts: [docs/LOOP.md](docs/LOOP.md). Renderer: [docs/RENDERER.md](docs/RENDERER.md). Bugs of the original engine: [docs/BUGS.md](docs/BUGS.md). Errors of the
decompilation: [docs/DECOMP_ERRORS.md](docs/DECOMP_ERRORS.md).

## Tools

Python 3; `local.json` (see `local.json.example`) names a Visual C++ 6.0 SP5 with the
Processor Pack, the retail `Rayman3.exe` (GOG) and a clone of the decompilation.

| Command | Purpose |
|---|---|
| `python -I tools/build.py [NAME] ["-DR3_OPTIMIZE=..."]` | the port with the current MSVC and CMake: `build/NAME/Rayman3.exe` (default `msvc`; a NAME starting with `clang` uses clang); the Vulkan renderer needs the Vulkan SDK |
| `python -I tools/ref/link.py` | builds the import with the original compiler, lists what is undefined |
| `python -I tools/ref/missing.py DECOMP [SIBLING]` | sorts that list by cause |
| `python -I tools/ref/symbols.py` | retail address of every symbol, read from the byte-exact functions |
| `python -I tools/ref/data.py` | initial values of the globals against retail |
| `python -I tools/ref/take_over.py` | a newer decompilation as a commit on the branch `decomp` |
| `python -I tools/ref/libs.py` | the third-party libraries, compared with retail |
| `python -I tools/trim.py --full` | counts what is left of the decompilation, updates LOOP.md; no count may rise |
| `python -I tools/headers.py` | declarations in `.c` files that belong into headers; `--write` moves them |
| `python tools/ref/both.py PICTURES [twice]` | our build and retail side by side, or ours twice: the first picture whose Direct3D calls differ |
| `python tools/ref/run.py [retail] SECONDS SHOTS` | run our build with the original's compiler, or retail, hidden: log and pictures |
| `python -I tools/ref/sizes.py` | variables with less room than in retail |
| `python -I tools/ref/calls.py FUNCTION` | every call of a function in the retail program |
| `python -I tools/names.py` | proper names for generic ones, from `docs/NAMES.tsv` |
| `python -I tools/ref/same.py` | functions whose machine code a change touches |
| `python -I tools/bugscan.py` | candidates for bugs of the original engine |
| `python -I tools/ref/both.py 1910 0 "$(cat docs/keys-moves.txt)" LEVEL=Intro_20` | our build and retail, played by a key script, picture by picture; `msvc` at the end: the port |
| `python -I tools/inotest.py`, `mixtest.py`, `filetest.py`, `userdirtest.py`, `videotest.py` | tests of the pads, of the mixer, of the paths of files, of the folders for settings and saved games, of the videos (against `binkw32.dll`) |
| `python -I tools/ref/angles.py` | which sines and arcs retail rounds at once, and what our source does |
| `python -I tools/ref/levels.py` | the same for the start of every level, also with `msvc` |
| `python3 -I tools/ref/wine.py` | the same on Linux with Wine, several levels at a time; `wine.py pack` on Windows collects what it needs |
| `python3 -I tools/ref/lnxrun.py PROGRAM GAME FOLDER LEVEL` | on Linux: a level of the Linux program with the clock and keys of `wine.py`, pictures as files; with `R3_SOUND` the sound, too, for `tools/soundcmp.py` and `tools/soundlag.py` |
| `python3 -I tools/lnxmath.py` | on Linux: the arithmetic of the Linux program against the results `mathtest.py` got from retail on Windows |
| `python -I tools/ref/order.py` | formulas whose terms the port calculates in another order than retail |
| `python -I tools/reciprocal.py` | divisions by a constant, which retail does as a multiplication |
| `python -I tools/ref/listing.py FUNCTION ..` | floating-point code of the original compiler |
| `python -I tools/mathtest.py [FUNCTION]` | arithmetic, SSE against the code of the retail program, bit for bit |
| `python -I tools/build.py asan "-DR3_SANITIZE=ON"` | the port with AddressSanitizer; played with `R3_PORT=asan` and `both.py ... msvc`, reports in `build/ref/run/msvc.asan.txt` |
| `python -I tools/build.py rtc "-DR3_RTC=ON"` | the same with the runtime checks of MSVC (`/RTC1`), played with `R3_PORT=rtc` |
| `python -I tools/ref/sanitize.py [LEVEL ...]` | a new game in every level with that build, every error once: `build/ref/asan.txt` |
| `python -I tools/syntax.py [clang] [PART ...]` | every source file, or those with PART in their path, through the current MSVC or clang, errors counted by kind |
| `python3 -I tools/gcc.py [clang] [linux] [-fanalyzer]` | on Linux: every C file through gcc with the headers of Wine (`linux`: without, as a Linux program), warnings by kind |
| `python -I tools/case.py [fix]` | include names spelled unlike the file |
| `python -I tools/warnings.py [analyze] [CODE ...]` | warnings of MSVC at `/W4` or `/analyze` by kind, or the places of some |
| `python -I tools/types.py [TYPE]` | types defined more than once, or in a source file although a header names them |
| `python -I tools/prototypes.py` | prototypes in headers that contradict the definition |

## Legal

Rayman is a trademark of Ubisoft. This project is not affiliated with or endorsed by Ubisoft.

The videos are read with [FFmpeg](https://ffmpeg.org) (LGPL 2.1 or later, built from its own source by `ports/ffmpeg` without its GPL parts).
