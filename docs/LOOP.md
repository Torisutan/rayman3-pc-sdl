# Working loop

One pass = one step, checked, committed. The tables are written by `python -I tools/trim.py`; everything else by hand. A lesson learned
in a pass goes into the rules here, a finished step out of the list: this file is always today's instruction.

## One pass

1. `git status` clean; look for a new state of the decompilation (`tools/ref/take_over.py`).
2. Take the first open step below. Without one that can be done now: the first file of the table.
3. By script where more than a handful of places are alike. Read a body before naming it (docs/NAMES.tsv, `tools/names.py`).
4. Edits of headers together, then one check (each recompiles everything, 1 to 2 minutes): `tools/ref/same.py` for changes that must not change code, else the maths test and the runs that exist by then.
5. After it, not beside it (`same.py` beside `syntax.py` takes 3 minutes; what runs on the Linux machine may run beside): `tools/trim.py --full`: no count may rise. Commit, one concern each. Update this file and the state in PLAN.md.

A function that `same.py` reports is looked into before the change is kept: `a + b` turned into `b + a` is the compiler's choice (even in a file nobody touched, after new declarations in a header), a
different load or conversion is a finding.

A call without a declaration is taken for `int`: a float comes back as rubbish (DECOMP_ERRORS.md 8), arguments are not checked. Only the
calls of `FUN_00401100` are left; no new one may come in.

Every file compiles with the current MSVC and with clang, a call against its declaration being an error: `tools/syntax.py` and
`tools/syntax.py clang` have to stay at 0 (with parts of paths behind it, only those files). A type has one definition, in its module's header: `tools/types.py`. It checks again
only the files whose headers changed. On a Linux machine `tools/gcc.py` and `tools/gcc.py clang` check every C and C++ file (only those whose text or headers changed are compiled again; `--all` for every one; side by side with `R3_JOBS=3` each): no errors,
and no warning of the kinds `-Wsequence-point`, `-Warray-bounds`, `-Wuninitialized`. `tools/prototypes.py` shows prototypes in headers that say something else than the definition
(`--write` corrects them); after it `same.py`, since a prototype decides about conversions.

Is an argument passed, is a result one byte or a float: `tools/ref/calls.py FUNCTION` shows every call in the retail program.

What a run shows: `tools/ref/run.py [retail] SECONDS SHOTS` logs faults with their callers, takes pictures, and with
`R3_WATCH=VARIABLE` lists who writes to it. `tools/ref/sizes.py` lists arrays that are shorter than in retail,
`tools/ref/inside.py` variables that in retail lie inside another one.

Ours against retail: `tools/ref/both.py PICTURES 0 KEYS=PICTURE:DIK:PICTURES,...` names the first picture whose Direct3D calls differ,
`TRACE=A-B` writes the difference to `build/ref/run/trace.diff`. Then `tools/ref/asm.py FUNCTION` sets our machine code beside retail's.
New arithmetic follows "Arithmetic" in PLAN.md; `tools/reciprocal.py` stays at 0, `tools/ref/order.py` without another order.
Look for a variable that is read and never written before reading the drawing code. 420 pictures take a minute.
The port (`tools/build.py`, then `both.py ... msvc`, `levels.py msvc`) draws bit for bit what retail draws: every picture that differs is a
finding. `CALLS=F,F,F` logs who calls these functions with what; `/O2` inlines much, `PORT=order` plays a build that does not
(`tools/build.py order "-DR3_OPTIMIZE=-O1 -Ob1 -Oi"`). A fault that a rebuild moves: suspect the harness too, it patches the program.

The VC6 build of our source rounds differently from retail: a last digit there is no error. A camera that drifts there is judged with `both.py ... noise`: our source built with other rounding (`/Op`). As far as
those two are apart, retail may be too; more is a finding. `LEVEL=Intro_20` starts a new game in that level (Rayman can move there
from picture 1000: `docs/keys-moves.txt` walks, jumps, hovers, hits, locks on, looks, rolls). `tools/ref/levels.py` runs every level.
`both.py ... twice` runs one program twice: `sk8_*` and `moor_00` do not repeat themselves exactly, retail neither (not the clock; the sound card's
play position is the suspect), so differences there count only beyond that. The credits (`staff`) are the same case.

All levels at once: `tools/ref/wine.py` on a Linux machine, about 15 minutes for all of them beside retail; every game is a job of its own, the sessions of one check go into one call. Under that load single levels differ now and
then (`menu_00`, `fact_22`) and match in the next run: a difference is repeated there and on Windows before it is a finding. Retail strays, too: once in
`keys-moves` from picture 1752 on. Whose hash the repeat confirms is right.
`tower_20` has two outcomes on Windows, in retail as well: pictures 876, 911, 946, 981 and 999 come with one hash or another, both programs draw both.
`menu_00` strayed in 2 of 12 runs on 2026-12-30 (from 720 or 770 on, about 100 to 160 pictures, the same number of calls), on both machines; in the third case (163 pictures from 720 on) it was retail, ours was the same as five more runs of each; for the first two it is not known:
keep the trace (`R3_TRACE=700-900`) when it happens again. What strays, found on 2026-12-31: one moving object starts its motion at a picture from 730 on, always a step of 5, and stops at 882; draws and calls stay the same, and one start always gives the same pictures. 48 runs of retail had 13 outcomes, each with its own start (the latest is after 810); runs on a busy machine started early. How often a pair differs says nothing by itself (0 of 3, then 5 of 5 on one day): when in doubt, the port before the change and the new one in turn, each beside retail, 8 rounds (6 and 4 differed that day). So keep the `.frames` of several runs of both and compare those with the same start; a start with other pictures than in retail is the finding. Of eight runs of the port seven were the same as one of retail, the eighth started at 760, which retail did not show (755 and 770 it did). "0 differ" counts only with all pictures (1000, `moves` 1910): `R3_SECONDS=200` for `levels.py`, and nothing beside it on the same machine.

After larger changes the builds `asan` and `rtc` play every level again (`tools/ref/sanitize.py`); on 2026-12-30 both had no reports in any level.

Nothing goes into BUGS.md before the retail program shows the same: the 209 functions that came as drafts have mistakes of their own.

No raw values: a parameter or field that takes one of several values has an enum type, defined in the module's header if there is none, and
the callers write its members. Not a byte or an `int` with `254` in the call.

`char` is for text. A number or flag of 8 bits is `signed char` or `unsigned char`: a plain `char` is unsigned on ARM, and `tools/gcc.py` compiles that way.

MSVC `/W4 /permissive-` and `/analyze` were gone through on 2026-12-30 (`tools/warnings.py`, `tools/warnings.py C4018` shows the places); a kind at 0
is in `ERRORS` of `tools/syntax.py`. Left on purpose: C4100 (functions of a table share their parameters), C4244 (settled with the CPA types; about 130 of 378 lines read, all meant), C4201 (standard
since C11), C5205 (maplay, will be replaced), C28251 (`WinMain`, goes with SDL), and of `/analyze` the possible null pointers, mostly the pattern "report the error, go on" (only the unusual ones were read). A new kind is a finding.

Stop and ask only for what the user alone can decide. Bugs of the engine go into BUGS.md, errors of the decompilation into DECOMP_ERRORS.md.

## Steps

- [ ] gcc and clang on Linux, `tools/gcc.py`, `tools/gcc.py clang`: 0 errors. C and C++. The `char` of the sound scripts was read: every instruction takes it as `unsigned char`, the sign matters nowhere (bugs 42 and 43 came of it). `-Wconversion` was read where the level is loaded and saved (`FIL`, `PLD`, `MMG`, `SCT`, `GamSave2.c`, `LoadGame.c`, `Initeng.c`; of the sign changes only the kinds): nothing is lost. A saved field holds up to 255 entries, its count is one byte in the file too. All kinds were read on 2026-12-30 (bugs 34 to 37) except `unused-parameter`, which is C4100; the variables that are set and never used are the programmers' own. Left on purpose: `bitwise-instead-of-logical` (both sides read their parameters), the conditions of the open bugs. Undefined behaviour while the game runs: `tools/build.py clang-ubsan -DR3_UBSAN=ON`, then `tools/ref/sanitize.py` with `R3_PORT=clang-ubsan`. Its result over all levels is `build/ref/clang-ubsan.txt`; left on purpose: the macros of DirectX 8, `a_stMatrix - 1` in `PC_DrawList.c`, the flat water in `PC_WaterFx.cpp`
- [ ] names, file by file from the table. Done: `PC_DrawList.c`, `PC_DrawObj.c`, `PC_DrawBuf.c`, `DisplayMenu2D.c`, `SnapShot.c`, `PC_WaterEffect.c`, `PC_WaterFx.cpp`, `PC_FireFx.cpp`, `PC_GrassFx.cpp`, `PC_HeatFx.c`, `PC_HatchLines.c`, `PC_ShadowVol.c`, `PC_Stencil.c`, `sndcunknownadpcm1.cpp`, `sndcunknownadpcm2.cpp`, `sndcsamplereaders.cpp`, `sndcactorprogramcontext.cpp`, `sndcextraeventactor.cpp`, `sndclinktypeactorcont.cpp`, `sndcuuid.cpp`, `sndldbin.cpp`, `sndthread.cpp`, `sndccmdinterface.cpp`, `sndcidobjinfo.cpp`, `sndcidobjptrmgr.cpp`, `sndvolume.cpp`, `PC_ConcatFile.c`, `PC_File.c`, `PC_Directory.c`, `Initeng.c` (both), `transition.c`, `AGO3.cpp`, `CAM_Shooter.c`, `DefineMenu2D.c`, `GamSave2.c`, `sndcpcstreamwavresobj.cpp`, `pld_call.c`, `PC_Surface.c`, `sndcpcstaticsound.cpp`, `PC_Quads.c`, `Tex.c` (Direct3D now in `PC_Texture.c`), `VID_Specif.c`, `AGO.c`, `PlayAnim.c`, `sndcwavresobj.cpp`, `loadarea.c` (opening of files and the CD check now in `MNC/Specif/PC_CD.c`), `sndcprogramresobj.cpp`, `snddatadirectory.cpp` (with `sndcdatadirectory.cpp`), `sndstdio.cpp` (now `SND/Specif/PC_Files.cpp`), `sndcsamplering.cpp`, `LNK_Proc.c` (no script uses it, so no session tests it), `SOL.c`, `PC_DrawMat.c`, `sndmpegdecoder.cpp` with the classes around it, `CpaError.c`, `PC_Particle.c` (no script creates a Toby, so no session tests it), `sndcactorresdata.cpp`, `sndcprogramresdata.cpp`, `sndcpcwavresdata.cpp` with `sndcpcwavresobj.cpp`, `sndactor.cpp`, `sndcsamplethread.cpp`, `snddsoundsystem.cpp`, `sndfilecache.cpp`, `sndsystem.cpp`, `FuncRay2.c` (the web page now in `AI/AIGame/Specif/PC_URL.c`), `Demos.c`, `INO.c`, `matsp.c`, `Function.c`, `ConvFunc.c`, `Basic.c`, `GameEng.c`, `Input.c`, `Light.c`, `PC_DeviceCaps.c`. The sound cannot be seen in the pictures: `R3_CALLS` with `fv_vSetVol`, `fv_vSetPitch`, `fv_vSetPan` of `CPCStaticSample` (retail 0x00429361, 0x004293da, 0x00429419; the port's from `build/msvc/Rayman3.map`) logs what is set; 1 to 3 % of the calls differ between two runs of retail too, and the port's values from the seventh digit on. It takes three addresses, a fourth is ignored. The sound programs: `f_bInterpret` and `f_vInterpretHdlr` of `CProgramResObj` (retail 0x0042add0, 0x0042a9e0) run in all five sessions, the timers (0x0042a140) in none. Streams: `CReadAheadBuffer::f_vFill` (0x0041a0c0) runs in all five; how often depends on how busy the machine is, 400 to 520 times in `swamp_60` in either game. `FUN_00419300` is one address for several classes: rename it by hand per class and give `same.py` `FUN_00419300=NEW`. Before a name is made up, look in the module's header for a declaration without a definition: it may be Ubisoft's own (`fn_vDisplayScrollTextMenu2D`). `ucTransparencyIsDeformed` and `ucIsDeformed` of the object are named after the message "The deformable objects have more uv layers"; the data sets them, what tells the two apart is a guess. `GLI_g_xAddedBrightness` is never written, `ulSpecialDrawFlags` come from the texture names (`_reflect1`, `_reflect2`, `_heatfx`)
- [ ] CPA's basic types in place of the decompiler's `int`, `long`, `float`, `unsigned char`: `MTH_tdxReal`, `ACP_tdxBool`, `ACP_tdxIndex`, the handles; module by module, by tool, `same.py` proves that no code changes
- [ ] no raw values: numbers that stand for something become members of an enum or named constants, flags get names, offsets into bytes become struct fields; where the enum is missing, it is defined (rule of the user, 2026-12-30). `tools/trim.py` counts what is left
- [ ] platform code into `<MODULE>/Specif`

## Strict compilers

Each stage starts when the one before is clean, and then stays on: a warning is an error from that day.

| Stage | Starts when | Settings |
|---|---|---|
| MSVC | the game runs from CMake | `/W4 /WX /permissive-`, `/analyze` for new code, `/RTC1` and `/fsanitize=address` runs |
| clang on Windows | MSVC is clean | `-Wall -Wextra -Wundef -Wvla -Wshadow -Werror`; address and undefined behaviour sanitizers |
| gcc, clang on Linux | SDL has replaced Windows (Phase 4) | the same with `-Wstrict-prototypes -Wold-style-definition`, gcc `-fanalyzer`; ASan, UBSan, LeakSanitizer; TSan for the loading and sound threads; `_GLIBCXX_ASSERTIONS` |
| 64-bit | the level loader widens its data | `-Wpointer-to-int-cast -Wint-to-pointer-cast -Wconversion` in the loader |
| aarch64 | Linux is done | build and test on a small ARM machine: `char` is unsigned there, alignment, no x87 or SSE; no `-ffast-math`, `-ffp-contract=off` everywhere (ARM would fuse multiply and add) |

## Counts

<!-- counts -->
| What | Start | Now |
|---|---|---|
| generic names | 1303 | 140 |
| prototypes of other files' functions in .c files | 384 | 27 |
| variables of other files declared in .c files | 102 | 1 |
| types defined in .c files | 191 | 94 |
| declarations inside functions | 36 | 7 |
| calls of the folded empty function | 39 | 0 |
| inline assembly | 21 | 5 |
| volatile, register | 43 | 33 |
| files outside Specif that use Windows | 21 | 13 |
| files the current MSVC refuses | 260 | 0 |
| distinct errors of the current MSVC | 801 | 0 |
| maths functions that differ from the original | 0 | 0 |
| functions called without a declaration | 194 | 0 |
<!-- end -->

## Next files

<!-- files -->
| File | Left | Most of it |
|---|---|---|
| `src/Ipt/ipt_main.c` | 5 | 3 types defined in .c files, 2 generic |
| `src/SND/sndcuuid.cpp` | 5 | 3 inline assembly, 1 prototypes of other files' functions in .c files |
| `src/rm3/engmain.c` | 5 | 5 generic |
| `src/AI/AIGame/ConvFild.c` | 4 | 4 types defined in .c files, 0 generic |
| `src/Ago/AGO2.c` | 4 | 2 generic, 2 types defined in .c files |
| `src/GAM/MultiVP.c` | 4 | 3 generic, 1 files outside Specif that use Windows |
| `src/GLI/Specif/PC_FireFx.cpp` | 4 | 4 types defined in .c files, 0 generic |
| `src/GLI/Specif/PC_WaterFx.cpp` | 4 | 4 types defined in .c files, 0 generic |
| `src/MMG/cpammg.c` | 4 | 3 types defined in .c files, 1 generic |
| `src/RAY/Specif/PC_Light.c` | 4 | 4 generic |
| `src/SND/sndcJingle.cpp` | 4 | 3 prototypes of other files' functions in .c files, 1 generic |
| `src/SND/sndcflowcontext.cpp` | 4 | 4 generic |
<!-- end -->
