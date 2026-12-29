# rayman3-pc-sdl: plan

A portable engine for Rayman 3: Hoodlum Havoc (PC), hard-forked from the byte-matching decompilation
[rayman3-pc-decomp](https://github.com/Torisutan/rayman3-pc-decomp). Windows and Linux first, then 64-bit. No game data in the
repository. Models: `rayman2-pc-sdl` (the aim, the rules) and `raymanm-pc-sdl` (nearest engine, order of the phases, test tools).

Boxes are ticked only when the item's proof has run. Findings and next steps go into **State** at the end.

## Rules

- Keep the engine's modules, file layout, data structures and naming style (CPA: `fn_v`, `p_st`, `ul`, `/* */`).
- SSE arithmetic is bit-identical to the original's x87 code (next section). A rounding difference is a bug.
- Platform code calls SDL directly in the module that owns it: no emulation of Win32 APIs, no `#define` of Win32 names.
- Removed code is deleted, not fenced. Never guess a name: `FUN_`/`DAT_` stay until evidence names them.
- Departures from retail go into `docs/DEVIATIONS.md`, bugs of the original into `docs/BUGS.md`, errors of the decompilation into
  `docs/DECOMP_ERRORS.md` (each made with its first entry). One concern per commit.

## Arithmetic

**Retail's game code computes at 24 bits, not at 53 as Rayman 2 and Rayman M do.** Evidence:

- `GLI/Specif/PC_Device.c` creates the Direct3D 8 device with the flags 0x44 or 0x24, without `D3DCREATE_FPU_PRESERVE` (2).
  Measured on Windows 11: `d3d8.dll` then sets the calling thread's FPU from 53 to 24 bits; with the flag it stays at 53.
- The device is created by the thread that made the window (`fn_bCreateMainDisplayScreen`), and the main loop reads that window's
  messages itself (`FUN_00402560`), which only the same thread can. Rayman M passes the same flags but runs its engine in a second
  thread, and a new thread starts at 53 bits: therefore `double` is right there and wrong here.

So every sum, product, quotient and root is rounded to `float` at once, which is what SSE does. Take care of:

| Case | In the port |
|---|---|
| order of a sum: VC6 regroups, mostly `(b + c) + a` for `a + b + c` | `MTH_M_xAdd3`, `MTH_M_xMulAddMulAddMul` have that order; lines that differ are written out |
| `sin`, `cos`, `atan`: the FPU does not round them to 24 bits | keep the result in a `double`, round after the next operation |
| `acos` | `MTH_fn_dACos`: the steps of the original C library, each rounded |
| `double` constants and variables | the result of each operation is still rounded to `float` |
| 32-bit MSVC computes some returned values on the FPU | the 32-bit build has to set its FPU to 24 bits at the start |

Do not copy the `double` forms of `raymanm-pc-sdl`. `python -I tools/mathtest.py` compares with the VC6 build of the import.

To confirm with the retail exe: that nothing sets the FPU again (`WinMain`, 0x00401630, is not decompiled), and whether
`MTH_fn_vInit` runs before or after the device exists (its tables depend on it; 24 bits assumed). `fn_vOneTrameThread`
(`GAM/transition.c`) runs the engine in a second thread while a level loads, in retail at 53 bits: the port uses 24 everywhere.

## Measured (2026-12-29, decompilation at dcb9ce4)

- 406 source files, all compile with VC6 SP5 + Processor Pack. The decompilation has never been linked.
- 209 functions (59,324 bytes, 5 %) have no body in the source, `WinMain` among them; 131 of them are 17 bytes or shorter.
- `tools/ref/link.py`, `tools/ref/missing.py`: 253 symbols undefined. 16 MPEG audio (third party), 35 system libraries, 5 known in the
  ledger under another name, 12 of the functions without a body, 19 defined but not visible, 80 with a body of the same name in Rayman M,
  86 found nowhere (JPEG and PNG among them). Many are wrong names of functions that exist: the comparison with retail masks addresses.
- For the same reason **no value of a global variable has ever been compared with retail**. 100 variables named by address lie between
  initialised ones and have no value in the source.
- Current MSVC, calls against their declarations as errors: 149 of 406 files clean, 759 distinct errors, nearly all missing or
  contradicting declarations.

## Phases

### Phase 0: a complete program
- [x] repository, untouched import as the first commit, VC6 build of it, list of what is missing
- [ ] **the retail `Rayman3.exe`** (GOG, MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`) and an installed game
- [ ] symbol addresses read from retail: for every relocation of a byte-exact function the address retail has there. Gives each
      name its address, shows wrong names and variables, and gives the initial value of every global
- [ ] initial values compared with retail and corrected
- [ ] the 209 missing functions, named ones first (renderer, `WinMain`, particles, sound decoder)
- [ ] reference: the import made complete, linked with VC6, runs menu and first level; exe and hash frozen
- [ ] test harness: scripted input, virtual clock, fixed random seed, a state hash per frame; two runs give the same

### Phase 1: modern 32-bit build
- [ ] CMake with MSVC and clang; one declaration per function; contradictions are errors
- [x] maths headers without assembly; first 56 functions and 3 tables bit-identical (`tools/mathtest.py`)
- [ ] every other use of `sin`, `cos`, `acos` and every sum of three or more looked through
- [ ] JPEG, PNG from vcpkg; the MPEG decoder of maplay (GPL) replaced; CD check and protection removed
- [ ] proof: scenarios and a sweep of all levels equal the reference in every frame, with both compilers

### Phase 2: SDL3
- [ ] window, input, gamepads, files, per-user settings, sound output, videos (Bink through FFmpeg)
- [ ] proof: scenarios unchanged, sound level per second as before

### Phase 3: renderer
- [ ] inventory of the Direct3D 8 states in use, then SDL_GPU in `GLI`; compared by screenshot with the Phase 2 build
- [ ] proof: scenarios unchanged, pictures reviewed, frame time no worse

### Phase 4: Linux, then 64-bit
- [ ] Linux with gcc and clang, strict warnings, AddressSanitizer
- [ ] level loader that widens the 32-bit data; Windows x64, Linux x86_64

### Phase 5: player features
- [ ] widescreen, high frame rates by interpolation, port options, releases

## State

- **Next:** the first open box of Phase 0. It needs the retail exe, which is not on the development PC.
- **Possible without it:** the declarations of Phase 1 (759 errors), and more functions in `tests/mathtest.c`.
- `tools/mathtest.py`: 0 of 59 differ; `MAT_fn_vInvertRotation` and `SCT_fn_vGetSymMatrixOfCameraInMirror` cannot run yet, they call
  functions that are missing. With the FPU at 53 bits the original's own code gives other results in 49 of 61.
- `tools/ref/listing.py FUNCTION`: the original compiler's floating-point code of a function, to read the order of a sum.
- `MTH_M_xSin` no longer rounds. Its other uses (about 40, most in `Ago/AGO.c`) are not checked yet; `MTH_M_xCos` still rounds.
- `MTH_M_xAdd3` and `MTH_M_xMulAddMulAddMul` add in VC6's usual order everywhere now; a use outside the test may be an exception.
- Order to try for the renderer and SDL parts: take them over from `raymanm-pc-sdl` where the module is the same.
