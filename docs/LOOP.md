# Working loop

One pass = one step, checked, committed. The tables are written by `python -I tools/trim.py`; everything else by hand. A lesson learned
in a pass goes into the rules here, a finished step out of the list: this file is always today's instruction.

## One pass

1. `git status` clean; look for a new state of the decompilation (`tools/ref/take_over.py`).
2. Take the first open step below. Without one that can be done now: the first file of the table.
3. By script where more than a handful of places are alike. Read a body before naming it (docs/NAMES.tsv, `tools/names.py`).
4. Edits of headers together, then one check (each recompiles everything, 1 to 2 minutes): `tools/ref/same.py` for changes that must not change code, else the maths test and the runs that exist by then.
5. After it, not beside it (that is slower): `tools/trim.py --full`: no count may rise. Commit, one concern each. Update this file and the state in PLAN.md.

A function that `same.py` reports is looked into before the change is kept: `a + b` turned into `b + a` is the compiler's choice, a
different load or conversion is a finding.

Nothing goes into BUGS.md before the retail program shows the same: the 209 functions that came as drafts have mistakes of their own.

Stop and ask only for what the user alone can decide. Bugs of the engine go into BUGS.md, errors of the decompilation into DECOMP_ERRORS.md.

## Steps

- [ ] functions called without a declaration (list: C4013 in `build/syntax.txt`): include or write the declaration. The compiler takes
      them for `int`: a float comes back as rubbish (DECOMP_ERRORS.md 8), a `char` flag with rubbish above it
- [ ] what `tools/headers.py` leaves (`build/headers.txt`): 31 contradictions by reading, 95 homeless need a header, 104 variables
- [ ] the calls of the folded empty function, each to the function that is meant; calls into nothing disappear
- [ ] the reference runs: its own folder instead of the Windows folder, a window instead of full screen
- [ ] scripted input, virtual clock, fixed random seed, state hash per frame; two runs give the same
- [ ] every file compiles with the current MSVC
- [ ] CMake: MSVC, then clang; the game runs like the reference
- [ ] types defined twice: one definition in the module's header
- [ ] names, file by file from the table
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
| generic names | 1303 | 1302 |
| prototypes of other files' functions in .c files | 384 | 212 |
| variables of other files declared in .c files | 102 | 89 |
| types defined in .c files | 191 | 191 |
| declarations inside functions | 36 | 36 |
| calls of the folded empty function | 39 | 39 |
| inline assembly | 21 | 21 |
| volatile, register | 43 | 43 |
| files outside Specif that use Windows | 21 | 21 |
| files the current MSVC refuses | 260 | 260 |
| distinct errors of the current MSVC | 801 | 782 |
| maths functions that differ from the original | 0 | 0 |
| functions called without a declaration | 194 | 194 |
<!-- end -->

## Next files

<!-- files -->
| File | Left | Most of it |
|---|---|---|
| `src/GLI/Specif/PC_DrawList.c` | 122 | 103 generic, 7 prototypes of other files' functions in .c files |
| `src/GLI/Specif/PC_DrawObj.c` | 118 | 93 generic, 11 variables of other files declared in .c files |
| `src/GLI/Specif/PC_DrawBuf.c` | 93 | 79 generic, 10 prototypes of other files' functions in .c files |
| `src/GAM/GameMenu2D/DisplayMenu2D.c` | 59 | 54 generic, 4 prototypes of other files' functions in .c files |
| `src/GAM/specif/PC/Initeng.c` | 55 | 39 generic, 10 prototypes of other files' functions in .c files |
| `src/GAM/GameMenu2D/DefineMenu2D.c` | 49 | 42 generic, 4 variables of other files declared in .c files |
| `src/GLI/Specif/PC_ShadowVol.c` | 47 | 44 generic, 3 types defined in .c files |
| `src/GLI/Specif/PC_WaterEffect.c` | 46 | 46 generic |
| `src/GLI/Specif/PC_WaterFx.cpp` | 46 | 29 generic, 11 declarations inside functions |
| `src/GLI/Specif/PC_DrawMat.c` | 45 | 42 generic, 1 prototypes of other files' functions in .c files |
| `src/SND/sndcunknownadpcm1.cpp` | 44 | 42 generic, 2 prototypes of other files' functions in .c files |
| `src/GLI/Specif/PC_Quads.c` | 42 | 35 generic, 3 prototypes of other files' functions in .c files |
<!-- end -->
