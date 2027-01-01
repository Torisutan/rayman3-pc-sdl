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
   takes from the debug information. Result of 2027-01-01, all 61 levels: 99.30 % of the pointers of `.ptr` are met, at least 98.3 % in every level, although an object
   that contradicts `.ptr` (the type has a pointer where the file has another number) is not followed. So one loader for all structures is possible.
   Not covered yet: the animation files of the families (`Anim/ani*.lvl`).
   - Needed by hand: what a union holds (linked object, script node, script variable), the kind of a geometric element, the length of arrays, the size of a dynamics
     block (`ulEndFlags`). About 40 short rules, all in the tool.
   - [ ] rules still missing: target of an object table (`wTypeOfTarget`), event (`ucTypeOfEvent`), visual set (`xType`), morph object, actor in the script memory
   - [ ] not met: bounding volumes behind a `COL_tdstBoundingSphere_` (presumably boxes), object type lists, scenes (`CINE_tdstCine_`), viewports
   - Members the sources call a number and the files fill with a pointer, to be typed: `szName`, `szLevelList`, `szAnimationSectionName`, `d_pTextsArray`,
     `p_szVideoName`, `ulNoComportInit`, `ulNoComportInitDefault`, and in `MOR_stMorphObject_`, `MOR_stMorphVector_`, `ISI_tdstISILOD_`
2. [ ] the 302 places, each with a type that is as wide as a pointer; numbers in place of sizes of structures
3. [ ] the loader, tried first in the 32-bit build: it copies a level structure by structure, and the sessions must give the same pictures
4. [ ] 64-bit builds: Linux x86_64, Windows x64, then aarch64. The arithmetic is checked with `tools/mathtest.py` and `tools/lnxmath.py`

If step 1 explains too little, the loaders are written by hand as in Rayman 2.
