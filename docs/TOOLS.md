# Tools

Python 3; `local.json` (see `local.json.example`) names a Visual C++ 6.0 SP5 with the
Processor Pack, the retail `Rayman3.exe` (GOG) and a clone of the decompilation.

| Command | Purpose |
|---|---|
| `python -I tools/build.py [NAME] ["-DR3_OPTIMIZE=..."]` | the port with the current MSVC and CMake: `build/NAME/Rayman3.exe` (default `msvc`; a NAME starting with `clang` uses clang, one starting with `x64` makes the 64-bit program); the Vulkan renderer needs the Vulkan SDK |
| `python -I tools/ref/link.py` | builds the import with the original compiler, lists what is undefined |
| `python -I tools/ref/missing.py DECOMP [SIBLING]` | sorts that list by cause |
| `python -I tools/ref/symbols.py` | retail address of every symbol, read from the byte-exact functions |
| `python -I tools/ref/data.py` | initial values of the globals against retail |
| `python -I tools/ref/take_over.py` | a newer decompilation as a commit on the branch `decomp` |
| `python -I tools/ref/libs.py` | the third-party libraries, compared with retail |
| `python -I tools/trim.py --full` | counts what is left of the decompilation, updates LOOP.md; no count may rise |
| `python -I tools/headers.py` | declarations in `.c` files that belong into headers; `--write` moves them |
| `python tools/ref/both.py PICTURES [twice]` | our build and retail side by side, or ours twice: the first picture whose Direct3D calls differ |
| `python tools/ref/run.py [retail] SECONDS SHOTS` | run our build with the original's compiler, or retail, hidden: log and pictures; with `msvc` the port, 32 or 64 bits (`R3_PORT=x64`), `msvc1`, `msvc2`, ... several at once; `R3_DEBUG=1` shows where a program ended that could not say so itself |
| `python -I tools/ref/sizes.py` | variables with less room than in retail |
| `python -I tools/ref/calls.py FUNCTION` | every call of a function in the retail program |
| `python -I tools/names.py` | proper names for generic ones, from `docs/NAMES.tsv` |
| `python -I tools/ref/same.py` | functions whose machine code a change touches |
| `python -I tools/bugscan.py` | candidates for bugs of the original engine |
| `python -I tools/ref/both.py 1910 0 "$(cat docs/keys-moves.txt)" LEVEL=Intro_20` | our build and retail, played by a key script, picture by picture; `msvc` at the end: the port |
| `python -I tools/inotest.py`, `mixtest.py`, `filetest.py`, `userdirtest.py`, `videotest.py` | tests of the pads, of the mixer, of the paths of files, of the folders for settings and saved games, of the videos (against `binkw32.dll`) |
| `python -I tools/win/package.py VERSION [x64release]` | the zip of a Windows release, 32 or 64 bits -> `dist/`: program without Direct3D 8, README, licences |
| `tools/linux/package.sh VERSION PROGRAM OUT_DIR deb appimage tarball` | the Linux packages; `.github/workflows/linux.yml` builds them on GitHub |
| `python -I tools/make_icon.py OUT.ico` | the icon |
| `python -I tools/wide.py [LEVEL]` | 64 bits: follows the structures of a level along the types of the sources (from `tools/wide_types.py`), counts which pointers of the file it meets |
| `tools/picttest.py` | photos as PNG and JPEG, written and read again |
| `python -I tools/ref/angles.py` | which sines and arcs retail rounds at once, and what our source does |
| `python -I tools/ref/levels.py` | the same for the start of every level, also with `msvc` |
| `python3 -I tools/ref/wine.py` | the same on Linux with Wine, several levels at a time; `wine.py pack` on Windows collects what it needs; 60 pictures a second, as the sounds decide what the game does next (`R3_FAST=1`: without that, only for a first look; `R3_PACE=12`: 12 a second, where the computer does not manage 60) |
| `python3 -I tools/ref/lnxrun.py PROGRAM GAME FOLDER LEVEL` | on Linux: a level of the Linux program with the clock and keys of `wine.py`, pictures as files; with `R3_SOUND` the sound, too, for `tools/soundcmp.py` and `tools/soundlag.py`; a program built with `-fsanitize=address` goes on after an error, the reports are in `out.txt` |
| `python3 -I tools/lnxmath.py` | the arithmetic of the Linux program, 32 or 64 bits, and of the 64-bit Windows program against the results `mathtest.py` got from retail |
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
