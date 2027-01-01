# rayman3-pc-sdl: plan

A portable engine for Rayman 3: Hoodlum Havoc (PC), hard-forked from the byte-matching decompilation
[rayman3-pc-decomp](https://github.com/Torisutan/rayman3-pc-decomp). Windows and Linux first, then 64-bit. No game data in the
repository. Model: `rayman2-pc-sdl` (the aim, the rules, the renderer). `raymanm-pc-sdl` has the nearest engine, but its public state is
old: a source of ideas, nothing is taken from it unchecked.

Boxes are ticked only when the item's proof has run. Findings and next steps go into **State** at the end.

## Rules

- Keep the engine's modules, file layout, data structures and names; new code follows "Conventions" below.
- SSE arithmetic is bit-identical to the original's x87 code (next section). A rounding difference is a bug.
- Platform code calls SDL directly in the module that owns it: no emulation of Win32 APIs, no `#define` of Win32 names.
- Removed code is deleted, not fenced.
- Every generic name (`FUN_`, `DAT_`, `Unknown`) gets a proper one: the original engine's own where a source for it exists, else one that
  says what the code does (decided by the user, 2026-12-30). Through [NAMES.tsv](NAMES.tsv) and `tools/names.py`, never by hand, so that
  imports get the same names. Read the body before naming; what is not understood waits.
- Code bent to reproduce the retail binary is written as the original's authors would have: no optimiser switches, no copy protection, no
  declarations inside functions, no private copies of prototypes and structures, no leftovers of register allocation. By script where
  possible. `tools/ref/same.py` shows whose machine code a change touches: for names and headers none may.
- Bugs of the original engine are fixed, each with `/* FIX(BUGS.md#n) */` and a row in [BUGS.md](BUGS.md). A fix that changes what the
  player sees waits until it can be compared in the running game.
- Errors of the decompilation go into [DECOMP_ERRORS.md](DECOMP_ERRORS.md), other departures from retail into
  [DEVIATIONS.md](DEVIATIONS.md). One concern per commit.

## Conventions

As the original engine writes them; Rayman 3's own files are the first model, `rayman2-pc-sdl` the second.

| What | Form |
|---|---|
| platform code | in `<MODULE>/Specif/`, one file per system behind one header of the module: `PC_System.c`, `LNX_System.c`, `sdl_ipt.c` |
| the platform's name | in file names and `#if` only, never in a function's name; a function that replaces a PC function keeps its name |
| functions | `<MOD>_fn_vName`, inside one file `fn_vName`; the letter gives the result (`v`, `b`, `l`, `ul`, `x`, `p_st`, `h`, ...) |
| variables | `g_` shared, `gs_` in one file, then the type: `ul`, `uc`, `sz`, `x` (real), `st`, `p_st`, `a_st`, `d_st` (allocated table), `h` |
| types, constants, macros | `<MOD>_tdst...`, `<MOD>_tde...`; `<MOD>_C_...`; `<MOD>_M_...` |
| text | `/* */` comments, `#endif /* NAME */` |

No file outside `Specif` calls Windows or DirectX. `tools/winapi.py` lists what the port takes from Windows, read from the objects of the
last build: 132 functions in 35 files on 2026-12-31, the start of Phase 2. For Phase 2 and 3 a `Specif` file per system replaces the PC's:

| Module | Files | For |
|---|---|---|
| `rm3`, `GAM`, `Erm`, `FIL`, `MNC` | `Specif/PC_*.c`, `GAM/specif/PC/*.c` | window, messages, threads, locks, date, folders, message boxes, CD |
| `Ino` | `Specif/sdl_ino.c` (done) | keyboard, mouse, gamepads, vibration |
| `Tmr`, `HMU`, `MMG` | `Specif/U_timer.c`, `Specif/PC_Sync.c`, `Specif/PC_Mmg.c` | clocks, locks, number of the thread |
| `SND` | `Specif/sdl_*`, `Specif/sndcpc*` | mixer and output, threads, streams (on SDL since 2026-12-31) |
| `VID` | `Specif/sdl_video.c` (done) | videos: FFmpeg reads and decodes, SDL plays the sound |
| `GLI` | `Specif/PC_*` | Direct3D 8 |

## Arithmetic

**Retail's game code computes at 24 bits, not at 53 as Rayman 2 and Rayman M do.** Evidence:

- `GLI/Specif/PC_Device.c` creates the Direct3D 8 device with the flags 0x44 or 0x24, without `D3DCREATE_FPU_PRESERVE` (2).
  Measured on Windows 11: `d3d8.dll` then sets the calling thread's FPU from 53 to 24 bits; with the flag it stays at 53.
- The device is created by the thread that made the window (`fn_bCreateMainDisplayScreen`), and the main loop reads that window's
  messages itself (`GAM_fn_vTreatMessages`), which only the same thread can. Rayman M passes the same flags but runs its engine in a second
  thread, and a new thread starts at 53 bits: therefore `double` is right there and wrong here.

So every sum, product, quotient and root is rounded to `float` at once, which is what SSE does. Take care of:

| Case | In the port |
|---|---|
| order of a sum or product: VC6 regroups, mostly `(b + c) + a` for `a + b + c` | the source has the order retail calculates in, read from its machine code by `tools/ref/order.py`; `MTH_M_xAdd3`, `MTH_M_xMulAddMulAddMul` have it built in |
| division by a constant: VC6 multiplies by the inverse | `x * (1.0f / C)`; `tools/reciprocal.py` lists what still divides |
| `sin`, `cos`, `tan`, `atan`: the FPU does not round them to 24 bits | keep the result in a `double`, round after the next operation; a function that returns such a value returns `double` |
| `sqrt` is rounded | `(float)sqrt(x)` before it is used further |
| `acos` | `MTH_fn_dACos`: the steps of the original C library before the arc tangent are rounded, the arc is not |
| `pow` | `MTH_fn_dPow`: whole and rest of the exponent as in the original C library, rest and result rounded (measured on the FPU: without it the last digit differs in 4 of 100). `exp`, `log`, `fmod` do not depend on the 24 bits |
| `double` constants and variables | the result of each operation is still rounded to `float`: constants are written `1.5f`, or MSVC calculates the whole line in `double` |
| 32-bit MSVC computes some returned values on the FPU | `GLI_vCreateDevice` sets the FPU to 24 bits, as Direct3D 8 does at this moment. With OpenGL and without it the camera of `moves` was some pixels off at picture 1700 (2026-12-31). Without an x87 (64 bits, ARM) the functions that still use it need a form of their own |

Do not copy the `double` forms of `raymanm-pc-sdl`. `python -I tools/mathtest.py` compares with the machine code of
the retail program, which it loads and calls.

Checked in the retail exe (2026-12-29): `WinMain` creates the window and runs the main loop itself, in one thread. The device is first
created inside the main loop (`GLI_xInitGli`), and no engine code sets the FPU's precision; only the C library and the inlined
conversions to whole numbers touch the control word. `MTH_fn_vInit` runs once, before that device exists, and yet **its tables
are built at 24 bits** too: with `double` steps the port left retail at picture 1030 of the moves session, with rounded steps it does
not leave it.

## Measured (2026-12-30, decompilation at 95a8445)

- 411 source files, a body for every function; its `drafts/` (209 functions, 5 %, not byte-exact) lie over the sources in the import.
- `tools/ref/link.py`: links with VC6, **no symbol undefined or defined twice**. Not run yet.
- `tools/ref/libs.py`: the libraries, built from their sources and compared with retail: libpng 1.0.9 180 of 180 functions, zlib 1.1.3 54 of
  54, jpeg 6b 293 of 293 (its files and memory come from the engine), maplay 66 of 72.
- `tools/mathtest.py`: 87 of 87 functions and tables bit-identical with the retail program.
- `tools/names.py`: 1439 generic names at the start.

## Measured before (2026-12-29, decompilation at dcb9ce4)

- 406 source files, all compile with VC6 SP5 + Processor Pack. The decompilation has never been linked.
- 209 functions (59,324 bytes, 5 %) have no body in the source, `WinMain` among them; 131 of them are 17 bytes or shorter.
- `tools/ref/link.py`: 253 symbols undefined.
- `tools/ref/symbols.py`: 5492 of the 5627 byte-exact functions compared again; their relocations give 8843 symbols a retail address, 233
  of the 253 undefined ones among them. Of those, 106 are a function the source has under another name (many of them empty functions the
  linker folded into one), 94 are code without a body, 33 belong to libraries. Only 3 names have two addresses (`build/ref/conflicts.txt`).
- `tools/ref/data.py`: of 1784 variables with a known address 1770 have retail's initial value. 12 of the other 14 are tables the copy
  protection encrypted, 2 are errors of the source ([DECOMP_ERRORS.md](DECOMP_ERRORS.md)). 60 variables have no known address yet.
- Current MSVC, calls against their declarations as errors: all 411 files are clean (at the start 149, with 759 distinct errors, nearly
  all missing or contradicting declarations).

## Phases

### Phase 0: a complete program
- [x] repository, untouched import as the first commit, VC6 build of it, list of what is missing
- [x] the retail `Rayman3.exe` (GOG, MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`) and an installed game
- [x] symbol addresses read from retail (`symbols.py`), initial values compared (`data.py`)
- [ ] the 135 ledger functions `symbols.py` does not confirm explained (35 not found, 100 differ)
- [x] the 209 missing functions, delivered by the decompilation (`tools/ref/take_over.py`)
- [x] the import with its libraries links with VC6
- [x] reference: the retail program itself, MD5 above, runs every level beside the port (`tools/ref/both.py`, `levels.py`)
- [x] test harness (`tools/ref/run.py`, `wine.py`, `lnxrun.py`): scripted input, virtual clock, a hash of each picture's Direct3D calls. Two runs give the same but for
      the levels that vary by themselves, in retail too ([LOOP.md](LOOP.md), [WIDE.md](WIDE.md)); `fact_40` is one of them: about 1 run in 20, v0.1.2 as well

### Phase 1: modern 32-bit build
- [ ] CMake with MSVC and clang; one declaration per function; contradictions are errors
- [x] maths headers without assembly; first 56 functions and 3 tables bit-identical (`tools/mathtest.py`)
- [ ] every other use of `sin`, `cos`, `acos` and every sum of three or more looked through
- [x] maplay, the MPEG decoder (GPL), is gone (2027-01-01), and the engine's MPEG sound with it: the PC game has none. All 5696 entries of `Data.hst` are ADPCM,
      `.hxc` and `.hos` name PCM and ADPCM only, and there is no chain of MPEG frames in `Data.hst`, `Data.hos` and the `.bnh` files
- [x] jpeg-6b, libpng and zlib are gone (2027-01-01): PNG through SDL 3.4, JPEG through libjpeg-turbo from vcpkg (`FIL/Specif/sdl_PictLib.c`, `tools/picttest.py`).
      Only photos use them, when `SnapShotFormat` in `Ubi.ini` names the format; the game's data has neither. The JPEG files are the old library's byte for byte
- [x] the DirectX 8 SDK is an option of the build (2027-01-01): without its two folders in `local.json` the program has Vulkan and OpenGL only, and building
      needs nothing old. `wood_50` after 900 pictures is the same picture with either build
- [x] protection removed (the CD check and the search for the CD are gone since 2026-12-31: nothing called the search, so neither ever found one)
- [ ] proof: scenarios and a sweep of all levels equal the reference in every frame, with both compilers

### Phase 2: SDL3
- [x] order: SDL in the build, clocks and locks (as in rayman2-pc-sdl: `sdl_timer.c`, `sdl_mmg.c`), message boxes, folders and settings, threads and output of
      the sound, input, window, videos. The harness replaces the clocks among the program's imports: SDL's have to go through it, too
- [x] threads, locks, clocks, message boxes, settings; sound output; window, cursor, pause (2026-12-31)
- [x] keyboard, mouse, pads with vibration (2026-12-31): `INO/INO.c` the devices, `INO/effect.c` the vibration, `INO/Specif/sdl_ino.c` SDL. Buttons in the order of a PlayStation 2 pad, for which the data is made; that gives the layout of the Xbox release: A jump, X fist, B life bar, Y look, LT roll, RT lock on, Start pause. In the menu `fn_vSetMenuPadActions` (`PLD/pld_call.c`) changes the data's actions: stick and directional pad move, A enters, B goes back, Y is the short cut to the bonus page. `tools/inotest.py` tests pads with a virtual one; the sessions press their keys through the messages of the window
- [x] pads SDL has no layout for (2026-12-31): used when there is no other pad; buttons 1 to 12 as in retail, the hat, the second stick for the camera (not of wheels and
      flight sticks: pedals do not rest in the middle). `INO_PC_*` names lost the `PC`
- [x] single Windows calls outside the graphics: demo messages, map names, free space, processor choice, name of the owner (2026-12-31)
- [x] start and settings (2026-12-31): `DPT/userdir.h`. Settings, saved games and pictures of the album are in `Documents\UbiSoft\Rayman 3`; the first
      start copies what the original left in the Windows folder, in the folder of the game and where Windows redirected them. `portable.txt` keeps
      all in the folder of the game; `RAYMAN3_USER_DIR` and `RAYMAN3_GAME_DIR` name the folders. No setup program and no DirectX test: missing
      settings are written with defaults (800 x 600 in a window, since 2027-01-01 full screen in the size of the desktop). `tools/userdirtest.py` tests it, with letters of
      several languages (names of files are UTF-8, `PC_Rayman3.manifest`)
- [x] choosing the folder of the game in a dialog when it is not found, as in rayman2-pc-sdl (2026-12-31): `DPT/Specif/sdl_gamedir.c`, remembered in
      `%APPDATA%\rayman3-pc-sdl\gamedir`; `tools/userdirtest.py` answers for the player, the dialog itself was never seen
- [x] videos (2026-12-31): `VID/Specif/sdl_video.c`, FFmpeg with only its Bink parts (`ports/ffmpeg`, as in raymanm-pc-sdl), no `binkw32.dll`. All pictures of
      the 20 videos are bit-identical to Bink's (`tools/videotest.py`), its colour rounding and its volume `(v / 256 - 1) / 127` are measured. Recorded
      beside Bink the sound has the same track and volume and no drift, and comes 0.1 s earlier. The settings `Video_*` are gone, they changed nothing visible
- [ ] icon of the program: retail's resources 101 (icon) and 129 (picture while the device is made again) were never in this repository; the latter goes with Phase 3
- [x] proof: scenarios unchanged, sound level per second as before. `tools/mixtest.py` holds the mixer to retail's volume and left/right tables, to
      length, loops and half signals.
      `wine.py` with `R3_SOUND=1` records port and retail (a silent device, `tools/ref/paced.c`), `tools/soundcmp.py` compares: on 2026-12-31 `moves`, `swamp_60`
      and `tower_20` differ from retail no more than retail from itself (half seconds: 0.2 to 0.3 dB in the middle).
      Again after the videos step: the levels vary no more than retail does. During Ubi.bik (pictures 121 to 240) the port differs every time by 1.5 to 3 dB: the harness
      shows the video at more than twice its speed, Bink then leaves out sound and the port does not. The first 2.4 s are the same to the millisecond

### Phase 3: renderer, as in rayman2-pc-sdl (decided by the user, 2026-12-29)
Own drivers, no SDL_GPU. Retail calls Direct3D 8 directly from about 15 files of `GLI/Specif` (fixed function, two texture stages, 29 render
states, vertex and index buffers, no shader programs). These calls go behind a table of driver entry points.
- [x] inventory of what each file needs from the device (2026-12-31): `docs/RENDERER.md`, with the order of the steps
- [x] the `GLI_DRV_` table (`GLI/Specif/GLI_Drivers.h`; 2026-12-31), one per driver; the first is Direct3D 8 itself, so the sessions go on comparing calls
- [ ] `GliGL3vf.dll/`: OpenGL 3.3 core, linked into the program, the first to take Vulkan's place. Picture as close to retail's as possible.
      It draws menu and levels like Direct3D (2026-12-31, `docs/RENDERER.md`); open: a real monitor
- [ ] `GliVKvf.dll/`: Vulkan 1.3 beside it, same picture, the default since 2027-01-01; what both use in `GliShared/`; shaders are files compiled into the driver.
      It draws menu and levels like Direct3D (2026-12-31); open: a real monitor
- [x] changing the renderer while the game runs (Alt+F11; 2026-12-31)
- [x] proof: scenarios unchanged, pictures compared with retail and between the drivers, frame time no worse (2026-12-31, all 61 levels; `docs/RENDERER.md`)
- Later, off by default, the original picture stays frozen: per-pixel light, HDR, shadows and the rest of what Rayman 2 has.

### Phase 4: Linux, then 64-bit
- [ ] Linux with gcc and clang, strict warnings, sanitizers (stages in LOOP.md). `tools/gcc.py linux` compiles as a Linux program, without the headers of Wine;
      `LNX_NAME.c` stands in for `PC_NAME.c`
  - [x] files (2026-12-31): the game goes on writing paths as on Windows, `FIL/Specif/sdl_Path.c` finds them, whatever their letters; `tools/filetest.py` on both systems
  - [x] scripts no longer read the memory of the program (2026-12-31): two instructions of the copy protection, used by no script in the 123 level files of the GOG version
  - [x] linking and first start (2026-12-31): `cmake` with `tools/linux-i686.cmake`, 32 bits; SDL of the distribution, FFmpeg configured as in `ports/ffmpeg`.
        Logo video, loading screen and title screen on Mesa's software renderer
  - [x] FFmpeg and the build in one command, `python3 -I tools/build.py` (2026-12-31); without anything prepared on Windows since 2027-01-01
  - [x] random numbers of Microsoft's library (`src/ACP/Specif/LNX_CLib.c`): glibc's go up to 0x7FFFFFFF, parts of the sound engine count on 0x7FFF
  - [x] arithmetic (2026-12-31): `tools/lnxmath.py`, 0 of 89 results differ from the retail program's
  - [x] sound (2026-12-31): `lnxrun.py` with `R3_SOUND` records through ALSA with the silent device of `wine.py`; `tools/soundcmp.py` and `tools/soundlag.py`
        beside retail in `moves`, `swamp_60`, `tower_20`: over all as loud to 0.2 dB, in the levels the waveforms are as alike as those of the Windows
        build (`tower_20` 0.997 and 0.995), all the sound earlier by one time (0.8 s in `moves`), as Linux loads faster and music runs on real time. The jingle
        before the menu has random parts, in retail too. Not recorded: PulseAudio, PipeWire, the videos
  - [x] gamepad and vibration (2026-12-31): `tools/inotest.py` on Linux, with a virtual pad of SDL, 0 wrong. No real pad was tried
  - [ ] levels (`tools/ref/lnxrun.py`: clock, keys and pictures as under Wine; `flash_20` from the logo video to picture 1000 and the session `moves`, 1910 pictures, equal in every 20th picture to the Windows build with OpenGL): pictures equal to those of the Windows build; mouse, a real screen
  - [x] all 61 levels with OpenGL compared with the Windows build (2027-01-01, `lnxrun.py`, 16 pictures each): no crash; 51 levels at most 0.02 % of the pixels off.
        `sk8_*`, `staff`, `knaar_70`, `flash_30`, `intro_15`, `menu_00` and `wood_50` vary by themselves. `menu_10` was 2.2 times too bright in one run and equal in the nine
        after it, cause unknown (filling fresh memory with patterns does not bring it back). With Vulkan (lavapipe) the same:
        no crash, 51 levels at most 0.02 %, the others those that vary by themselves, and `fact_22` with 0.03 % (equal with OpenGL)
- [x] aarch64 on a small ARM machine: all 61 levels equal to Linux x86_64 but for the secret code in `staff` (2027-01-01)
- [x] packages for aarch64 (2027-01-01), built by GitHub: the AppImage with OpenGL and the folder with Vulkan (both software) reach the title screen on the small ARM machine;
      the `.deb` was only started without a game. Not published yet
- [x] level loader that widens the 32-bit data, tried in the 32-bit program: [WIDE.md](WIDE.md)
- [x] Linux x86_64: all 61 levels equal to the 32-bit program ([WIDE.md](WIDE.md), step 4)
- [x] Windows x64: all 61 levels equal to the 32-bit program (2027-01-01)
- [x] 64-bit packages (2027-01-01): zip for Windows x64, AppImage, folder and `.deb` for Linux x86_64, all started with the game except the `.deb`; published with v0.1.1

### Phase 5: player features
- [x] zip for Windows (2027-01-01): `tools/win/package.py`
- [x] `recomplauncher.json` (2027-01-01) and the exit codes it explains (`RM3/exitcode.h`): 10, 14, 15 and 18 seen on Linux, 11 on Windows. Not yet tried with the
      launcher itself
- [x] packages for Linux (2027-01-01): `tools/linux/package.sh`, built by `.github/workflows/linux.yml`; icon by `tools/make_icon.py`. The AppImage of the first run reaches the title screen in WSL (software OpenGL)
- [x] v0.1.2 (2027-01-01): ARM packages, widescreen, fast monitors; the files of the release compared with v0.1.1 in all levels (Windows, 64 bits)
- [x] v0.1.3 (2027-01-01): page Video, full screen from the start, displays at the edges; what was tested: [HANDOFF.md](HANDOFF.md)
- [x] first release, v0.1.0 (2027-01-01): entry in `.recomp.json` under `launchers`, status
      `released`; `python -I tools/screenshots.py` for the pictures of the README
- [x] widescreen (2027-01-01): [DEVIATIONS.md](DEVIATIONS.md). In 4:3 compared with v0.1.1 in all levels. In 16:9 the middle of the picture was compared with
      the 4:3 picture in the first 1000 frames of all levels: every text and display is in its place; what differs are random things and the movements of characters
      seen earlier. Picture 1000 of each level looked at as a whole. 21:9 and 32:9 seen in a few scenes
- [x] widescreen, late effects and photos (2027-01-01): a photo was taken by a test build and seen in the album. Heat and circles on water are in the code only: no texture
      of the game has `_heatfx` or `watereffect` in its name. Reflections (`_reflect1`, `_reflect2`; only in full screen, as in the original) seen in `swamp_60` and `swamp_82`,
      on Linux with OpenGL, in 16:9 as in 4:3
- [x] widescreen: score and life bar at the outer edges (2027-01-01, wish of the user); seen in 16:9 and 21:9, the life bar of a boss not seen in the game
- [x] high frame rates: no interpolation is needed, the engine makes as many steps a second as the monitor has pictures, up to 209. `R3_RATE=120` of
      `tools/ref/lnxrun.py` plays a level on such a monitor. What depended on the length of a step: BUGS.md 123 to 126. The start of all 61 levels was compared
      at 60 and 120 Hz (2027-01-01); not seen yet: longer play, and a real fast monitor
- [x] port options (2027-01-01): the page Video of the options, full screen, size and renderer, changed in the game (`GAM/GameMenu2D/ScreenMenu2D.c`). Tried in the menu
      and in a level with Vulkan and OpenGL; full screen on an invisible screen on Linux and, by hand, on Windows

## State

- Newest summary: [HANDOFF.md](HANDOFF.md).
- **Work goes on by [LOOP.md](LOOP.md)**: its steps, counts that may only fall, strict compiler settings and when they start.
- 2026-12-30: **the port, built by CMake with the current MSVC (`/O2`, SSE2), draws what retail draws, to the last bit of every
  Direct3D call**: the intro and first level (1000 pictures), a session in `Intro_20` that walks, jumps, hovers, hits and looks (1910),
  and the start of 57 of the 61 levels (1000 each). In the other four, `sk8_*` and `moor_00`, retail itself draws up to 200 pictures
  differently from run to run, and the port differs from it by as many. Still on Direct3D 8, Bink and Windows. The numbers below are
  those of the build with the original's compiler, which orders sums in its own way.
- `tools/ref/run.py` runs the working tree, built with the original's compiler, and the retail program in the same way, hidden and muted
  (`tools/ref/run.c` answers for the Windows folder, registry, focus, DirectPlay). 2026-12-30: both play the first video with equal
  pictures and reach the title screen; with the virtual clock the title screen (685 pictures) and the menu up to the
  name of a new game are equal, every Direct3D call to the last bit; the first level (630 pictures) has the same calls in every
  picture and differs in rounding only, where VC6 orders the sums of our portable C differently
  (`tools/ref/both.py`). A new game starts in each of the 60 levels, walks and jumps like retail (`tools/ref/levels.py`, 1000
  pictures): 52 have the same calls in every picture. `fact_40`, `fact_55`, `tower_20`, `wood_19` differ in a few, as our source
  built with other rounding does; `sk8_*` and `moor_00` in a few that also differ between two runs of one program.
- All 61 levels and `moves` at 60 pictures a second beside retail (Wine, 2027-01-01): 55 of 62 have the same calls in every picture, all the same textures.
  `fact_34`, `fact_55`, `tower_20`, `wood_19`, which differed in earlier runs, are equal: when a sound ends decides whether the next one may start,
  a random sound takes a number of `rand()`, and in a run faster than real time the two programs did not agree on that (`fact_34`, picture 878).
  Where the computer does not manage 60 pictures a second, the slower program is further in its sounds: `fact_40`, `moor_00` and `menu_00` differ then, and
  are equal at 12 (`R3_PACE=12`, `fact_40` three times). Left are `sk8_00`, `sk8_10`, `sk8_20` and `staff`, about 200 pictures: retail differs from itself there, too
  (`sk8_00` and `staff` at 12 pictures a second: 40 and 39 pictures).
- 15 bugs of the engine fixed, 3 open; 19 errors of the decompilation, 16 corrected. The fixes have been compared with retail up to the
  start of the first level.
- `tools/bugscan.py`: run it again when more files compile.
- `tools/ref/listing.py FUNCTION`: the original compiler's floating-point code of a function, to read the order of a sum.
- Sines, cosines, tangents and arcs stay unrounded until the next operation, as on the FPU: `tools/ref/angles.py` reads from
  retail's code which results it stores at once and which not; all 60 engine functions with such calls agree with it.
- `MTH_M_xAdd3` and `MTH_M_xMulAddMulAddMul` add in VC6's usual order everywhere now; a use outside the test may be an exception.
