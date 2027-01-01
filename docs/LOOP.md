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
keep the trace (`R3_TRACE=700-900`) when it happens again. What strays, found on 2026-12-31: one moving object starts its motion at a picture from 730 to 835 (the faster the machine runs, the later), always a step of 5, and stops at 882; draws and calls stay the same, and one start always gives the same pictures. 48 runs of retail had 13 outcomes, each with its own start (the latest is after 810); runs on a busy machine started early. How often a pair differs says nothing by itself (0 of 3, then 5 of 5 on one day): when in doubt, the port before the change and the new one in turn, each beside retail, 8 rounds (6 and 4 differed that day). So keep the `.frames` of several runs of both and compare those with the same start; a start with other pictures than in retail is the finding. Of eight runs of the port seven were the same as one of retail, the eighth started at 760, which retail did not show (755 and 770 it did). "0 differ" counts only with all pictures (1000, `moves` 1910): `R3_SECONDS=200` for `levels.py`, and nothing beside it on the same machine.

The calls do not show what is in a texture. So `run.c` writes a hash of all levels of each texture at its first use to `PROGRAM.textures`, and
`wine.py` compares these too. That matters: until 2026-12-31 the port was linked with the `d3dx8.lib` of the DirectX 8.0 SDK, retail has the one of 8.1;
the old one reduces and compresses textures differently (60 of 62 differed). Not covered: what the game writes into vertex buffers and into
textures after their first use. Drawn with real pixels, the first 900 pictures of `moves` are equal but for a flying creature of a few pixels
(704 to 779), which differs between two runs of retail as well.

The transitions between levels are gone (last in 1a4e191): in retail `fn_vSetDoTransition` is only called with 0 (0x004450cf, 0x00447cbd) and nothing
else writes the variable, so the game never begins one and its second thread is never woken. The levels' `transit.lvl` is read all the same, it holds
the world and its main characters: `fn_bLevelHasTransitionMemory` stays.

After larger changes the builds `asan` and `rtc` play every level again (`tools/ref/sanitize.py`); on 2026-12-30 both had no reports in any level.

Nothing goes into BUGS.md before the retail program shows the same: the 209 functions that came as drafts have mistakes of their own.

No raw values: a parameter or field that takes one of several values has an enum type, defined in the module's header if there is none, and
the callers write its members. Not a byte or an `int` with `254` in the call. `tools/flags.py` knows which names belong to which field (`GROUPS`) and to
which `switch` (`CASES`): add the group there, look at the dry run, then `--write`. The sibling ports often have the original name (`git grep` in them).

`char` is for text. A number or flag of 8 bits is `signed char` or `unsigned char`: a plain `char` is unsigned on ARM, and `tools/gcc.py` compiles that way.

MSVC `/W4 /permissive-` and `/analyze` were gone through on 2026-12-30 (`tools/warnings.py`, `tools/warnings.py C4018` shows the places); a kind at 0
is in `ERRORS` of `tools/syntax.py`. Left on purpose: C4100 (functions of a table share their parameters), C4244 (settled with the CPA types; about 130 of 378 lines read, all meant), C4201 (standard
since C11), C28251 (`WinMain`, goes with SDL), and of `/analyze` the possible null pointers, mostly the pattern "report the error, go on" (only the unusual ones were read). A new kind is a finding.

Stop and ask only for what the user alone can decide. Bugs of the engine go into BUGS.md, errors of the decompilation into DECOMP_ERRORS.md.

## Steps

- [ ] gcc and clang on Linux, `tools/gcc.py`, `tools/gcc.py clang`: 0 errors. C and C++. The `char` of the sound scripts was read: every instruction takes it as `unsigned char`, the sign matters nowhere (bugs 42 and 43 came of it). `-Wconversion` was read where the level is loaded and saved (`FIL`, `PLD`, `MMG`, `SCT`, `GamSave2.c`, `LoadGame.c`, `Initeng.c`; of the sign changes only the kinds): nothing is lost. A saved field holds up to 255 entries, its count is one byte in the file too. All kinds were read on 2026-12-30 (bugs 34 to 37) except `unused-parameter`, which is C4100; the variables that are set and never used are the programmers' own. Left on purpose: `bitwise-instead-of-logical` (both sides read their parameters), the conditions of the open bugs. Undefined behaviour while the game runs: `tools/build.py clang-ubsan -DR3_UBSAN=ON`, then `tools/ref/sanitize.py` with `R3_PORT=clang-ubsan`. Its result over all levels is `build/ref/clang-ubsan.txt`; left on purpose: the macros of DirectX 8, `a_stMatrix - 1` in `PC_DrawList.c`, the flat water in `PC_WaterFx.cpp`
- [x] names, file by file from the table; `tools/names.py` lists 0. Fields nobody reads are called `...NotUsed`, the names in front of its pattern are Ubisoft's own. No session tests `PC_Particle.c` (no script creates a Toby) and `LNK_Proc.c` (no script uses it). The sound cannot be seen in the pictures: `R3_CALLS` with `fv_vSetVol`, `fv_vSetPitch`, `fv_vSetPan` of `CPCStaticSample` (retail 0x00429361, 0x004293da, 0x00429419; the port's from `build/msvc/Rayman3.map`) logs what is set; 1 to 3 % of the calls differ between two runs of retail too, and the port's values from the seventh digit on. It takes three addresses, a fourth is ignored. The sound programs: `f_bInterpret` and `f_vInterpretHdlr` of `CProgramResObj` (retail 0x0042add0, 0x0042a9e0) run in all five sessions, the timers (0x0042a140) in none. Streams: `CReadAheadBuffer::f_vFill` (0x0041a0c0) runs in all five; how often depends on how busy the machine is, 400 to 520 times in `swamp_60` in either game. `FUN_00419300` is one address for several classes: rename it by hand per class and give `same.py` `FUN_00419300=NEW`. Before a name is made up, look in the module's header for a declaration without a definition: it may be Ubisoft's own (`fn_vDisplayScrollTextMenu2D`). `ucTransparencyIsDeformed` and `ucIsDeformed` of the object are named after the message "The deformable objects have more uv layers"; the data sets them, what tells the two apart is a guess. `GLI_g_xAddedBrightness` is never written, `ulSpecialDrawFlags` come from the texture names (`_reflect1`, `_reflect2`, `_heatfx`)
- [x] CPA's basic types in place of the decompiler's `float`, `short`, `unsigned char`: `MTH_tdxReal`, `ACP_tdxBool`, `ACP_tdxIndex`, by the prefix of the name: `tools/basetypes.py` (`--write`; it must list 0). Not in the sound library, the effects, videos and pictures. `int b...` stays: another C type
- [x] the handles in place of `struct X_*` where the name says `h...`: 78 typedefs in `include/HDL.h` (names from Rayman 2 and from the lists of Rayman 3), put in by the same tool. Left: casts to `struct X_*`, and names with `h` whose type has no handle of Ubisoft's (`COL_tdstCollideObject_`, `stDevice`, `ISI_tdstISI_`)
- [x] no raw values: numbers that stand for something become members of an enum or named constants, flags get names, offsets into bytes become struct fields; where the enum is missing, it is defined (rule of the user, 2026-12-30). `tools/trim.py` counts what is left: 88 numbers that a name would not explain (number formats, sound settings, camera times, 50 and 60 Hz)
- [x] platform code into `<MODULE>/Specif`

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
| generic names | 1303 | 0 |
| prototypes of other files' functions in .c files | 384 | 0 |
| variables of other files declared in .c files | 102 | 0 |
| types defined in .c files | 157 | 11 |
| declarations inside functions | 36 | 0 |
| calls of the folded empty function | 39 | 0 |
| inline assembly | 21 | 0 |
| volatile, register | 43 | 3 |
| files outside Specif that use Windows | 29 | 0 |
| files the current MSVC refuses | 260 | 0 |
| distinct errors of the current MSVC | 801 | 0 |
| maths functions that differ from the original | 0 | 0 |
| functions called without a declaration | 194 | 0 |
| `long`, 64 bits wide on Linux x86_64 (tools/nolong.py) | 2759 | 0 |
| raw values | 1464 | 72 |
<!-- end -->

## Next files

<!-- files -->
| File | Left | Most of it |
|---|---|---|
| `src/AI/AIGame/Function.c` | 6 | 6 raw values, 0 generic |
| `src/AI/AIGame/Keyword.c` | 6 | 6 raw values, 0 generic |
| `src/GAM/Actions/CollSet.c` | 5 | 5 raw values, 0 generic |
| `src/PLD/pld_call.c` | 5 | 5 raw values, 0 generic |
| `src/Ago/AGO3.cpp` | 4 | 4 raw values, 0 generic |
| `src/GLI/Specif/PC_FireFx.cpp` | 4 | 4 types defined in .c files, 0 generic |
| `src/GLI/Specif/PC_WaterFx.cpp` | 4 | 4 types defined in .c files, 0 generic |
| `src/SND/sndcadpcmdecoder.cpp` | 4 | 4 raw values, 0 generic |
| `src/SND/sndcadpcmdecoderblock.cpp` | 4 | 4 raw values, 0 generic |
| `src/GAM/specif/PC/Demos.c` | 3 | 3 raw values, 0 generic |
| `src/ISI/ISI.c` | 3 | 3 raw values, 0 generic |
| `src/SND/sndcuuid.cpp` | 3 | 2 raw values, 1 types defined in .c files |
<!-- end -->
