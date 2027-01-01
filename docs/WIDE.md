# 64 bits

The level files hold the structures of a 32-bit program, pointers included. What stands in the way of a 64-bit build, and the way chosen. Started 2027-01-01.

## Counted

- All 434 sources compiled as a 64-bit Linux program (gcc, syntax only): 302 places in 43 files put a pointer into 32 bits or take one out; most in
  `GAM/GamSave2.c` (57), `Ago/AGO2.c` (48), `AI/AIGame/Procedu1.c` (23). The compiler does not see reads through casts like `*(int *)(p + 0x20)` and sizes written as numbers.
- 115 pairs of `.lvl` and `.ptr` in the GOG release. `.ptr` names every pointer of its area: 1,821,120 and 16,126 links between areas, all at
  multiples of 4, none twice. About 1.8 % of the words of an area are pointers.

## Way

As in rayman2-pc-sdl the levels are widened when they are loaded, not before, and the structures in the sources stay as they are. There about 11,000 lines do it, one
loader for every kind of structure. Here `.ptr` already says where the pointers are; what is missing is where the structures begin and what they are. The compiler
knows their layout for both sizes. So, if step 1 holds: one loader for all, with tables made from the debug information of a 32-bit and a 64-bit build.

1. [x] `tools/wide.py`: walks a level from its first structures (`PLD_fn_vLoadFix`, `PLD_fn_vLoadLevel`) along the types of the 32-bit build, which `tools/wide_types.py`
   takes from the debug information. Result of 2027-01-01: in all 61 levels every pointer of `.ptr` is met, and no structure has a pointer where the file has another
   number. So one loader for all structures is possible. The GOG release has no animation files of families: its 115 pairs are `fix`, 61 levels, 53 transitions.
   - Needed by hand: about 50 short rules, all in the tool: what a union holds (linked object, script node, script variable, visual set), the kind of a geometric
     element, the length of arrays that contain pointers, the size of a dynamics block (`ulEndFlags`).
   - Learned: an object table holds events too (`wTypeOfTarget` 5); events of type 2 and up hold a number in `p_xEvent`; the numbers of sounds which the game
     replaces by pointers after loading are all listed by the level; an actor in a script variable is given by itself or by its super object.
   - Structures overlap nowhere (looked at in `wood_50`; the dynamics blocks only seem to, by their variable size). What holds no pointers has the same layout in both
     sizes, so the loader copies everything between the structures as it is and needs no lengths for it. Checked in all 61 levels: two structures share bytes only
     where one is a member of the other (the anchor of a list, a pointer in `AI_tdstAIModel_`) or a dynamics block is shorter than its type; pointers to such members need the new offset inside the outer structure.
   - `long` is 64 bits wide on Linux x86_64 and is gone from the sources: `int` everywhere, by `tools/nolong.py`; the machine code of the 32-bit program is the same.
   - What `fix` holds is found from its own first structures, all 18,523 pointers. So it can be widened once, before any level is there; a level only sets links in it
     (`hFatherDyn`, `hNextBrotherDyn`, ... of the super objects).
   - No member of the level data that the files fill with a pointer is declared as a number any more (`tools/wide.py LEVEL` lists them).
2. [x] the 302 places, each with a type that is as wide as a pointer; numbers in place of sizes of structures. Left of them: the seven in the loader (`MNC/load/loadarea.c`), which step 3
   replaces. Objects and channels of the sound system are `SND_tdxObjectId` and `SND_tdxSampleChannel` (`SND/sndids.h`), as wide as a pointer.
   Windows x64, where `long` stays 32 bits, had 66 more places (Visual C++, `/w14311 /w14312`), most in the memory manager `MMG/cpammg.c`: done, a unit of it is as wide
   as a pointer. Six are left, all in the same loader.
   The compiler does not see them all. Found by reading and done: the nodes of the scripts were copied through `ulValue` and stepped over with `+ 8`, nine places read
   members at written out offsets. Every `lValue` and `ulValue` of a script value was looked at on 2027-01-01: comparisons, conditions and
   loops use `xWideValue`, and `fn_p_stEvalTree` widens every number, because scripts give 0 for a handle. The elements of an array have the size of their type
   (`M_ARRAY_ELEMENT`): numbers and vectors stay as in the files, only handles grow. A module in a script is a number, not a pointer.
   `fn_p_ExecuteVariable` called x86 code of the copy protection out of the level data, impossible in 64 bits; none of the 178,000 function nodes of the 61 levels
   is this one. It skips its arguments now.
3. [x] the loader (`MNC/load/WideArea.c`). The file stays in memory as it is and what has no pointers inside is used there; the 174 structures with pointers are
   rebuilt beside it. `tools/wide_gen.py` writes their tables (`WideTab.h`, `WideTab.c`) from the types; the compiler puts in the native offsets, and a 32-bit
   build checks the offsets of the files. `PLD/PldWide.c` names the pointers in the header of a file, from which all others are followed. A level is read together with
   its transition, because the number of light tables stands in the header of the level.
   **Try it in 32 bits:** `python -I tools/build.py widen -DR3_WIDEN=ON` rebuilds everything too, puts 64 bytes between structures that do not follow each other, and
   writes `wide.log` with the pointers nobody rebuilt. None is left in `fix`, four in `Intro_20` and in `swamp_60`: `NotUsedList`, which `PLD_fn_vLoadLevel` skips.
   `moves`, `swamp_60`, `knaar_10` and `tower_20` give the pictures of retail (4910, none differs; 2027-01-01).
   What this found: the script memory of an object created in the game is written behind its mind, where the file leaves room
   (`fn_vSimulateMindAllocationFromAnotherMind`); the loader leaves room there as well.
4. 64-bit builds
   - [x] **Linux x86_64** (2027-01-01): runs all 61 levels without a crash, and in 1000 pictures each, every 100th compared, no pixel differs from the 32-bit
     program. Only the secret code in `staff` does: a new game draws a random number that contains the address of a variable. No real screen was tried yet.
     What had to change: the memory pools are twice as large; the programs of the sound banks leave four bytes for an address and get a number from a table
     (`SND/sndprogref.hpp`); the handle of no material is extended with its sign; and written-out sizes and offsets became types and members. The last
     kind crashed the collision of spheres and boxes (`COL/CollElts.c`), and morphed figures stood in a wrong pose, because `MOR/specif/morph.c` copied the data
     of the bones with the size of a cone, which is the same 12 bytes in 32 bits only.
   - [x] **Windows x64** (2027-01-01, `tools/build.py x64`, without the Direct3D 8 renderer): all 61 levels, 1000 pictures each, and the session `moves`, 1910, every 100th
     compared on a real graphics card with Vulkan, the programs of v0.1.1: `moves` and 49 levels equal the 32-bit program in every pixel. The other 12 (`fact_50`, `fact_55`,
     `flash_10`, `flash_30`, `intro_17`, `intro_20`, `menu_00`, `moor_00`, `moor_19`, `staff`, `tower_20`, `wood_50`) vary by themselves: eleven of them differ as much when a program
     is compared with itself, and in `tower_20` twelve runs of each program draw the same variants, equally often. (An earlier comparison of this day, said to be of all levels, sent no
     keys and saw the title screen only.) Not tried: its sound, playing by hand.
     Visual C++'s check of the stack found what had gone unnoticed on Linux: four functions of the AI gave `fn_p_stEvalTree` an `int[4]` for a `tdstGetSetParam_`, which is larger
     in 64 bits. AddressSanitizer on Linux x86_64 (61 levels, 600 pictures each) finds these and, now that they are fixed, nothing else.
   - [x] aarch64 (2027-01-01, a small ARM machine with Debian 13 and an SDL 3.4 of its own): builds, the arithmetic is retail's in all 89 functions, and 300 pictures of
     `wood_50` are equal to those of Linux x86_64 in every pixel. Nothing had to change in the sources, only `-fsigned-char`. All 61 levels, 1000 pictures
     each, and the session `moves`, every 100th compared: equal to Linux x86_64, except the secret code in
     `staff`: with the address of `g_aForKeyAlgo` of the ARM program as its seed, x86_64 draws the same picture. Software OpenGL; its graphics chip was not tried
   The arithmetic (`tools/mathtest.py`, `tools/lnxmath.py`, 2027-01-01): 0 of 89 functions differ from retail, in the 32-bit and in the 64-bit programs for Windows and Linux
   Saved games (2027-01-01, Windows): a new game saved by the 32-bit and by the 64-bit program gives the same 510 bytes, but for the 16 random ones. Each program continues the
   save of the other, 28 pictures equal. Only a save from the beginning of the game was tried.

If step 1 explains too little, the loaders are written by hand as in Rayman 2.
