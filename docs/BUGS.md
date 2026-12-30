# Bugs of the original engine

Bugs the retail executable itself has. The decompilation keeps them; the port fixes them. Each site carries `/* FIX(BUGS.md#n) */`; the
original code is in the import commit. A place where the source differs from retail is not a bug of the engine: it goes into
[DECOMP_ERRORS.md](DECOMP_ERRORS.md).

A bug is entered when retail's own code shows it: the function is byte-exact, or its machine code was read. "Fixed" means changed and
compiled; **no fix has been seen running yet**, there is no game to run (docs/PLAN.md, Phase 0).

## Fixed

| # | Function (file) | Symptom | Cause | Fix |
|---|---|---|---|---|
| 1 | `fn_vSortListByFamily`, `fn_vSortListByModel`, `fn_p_stListSort` (`AI/AIBase/List.c`) | Heap overrun when a script filters or sorts a list of objects. | The work array gets one byte per entry; the entries are pointers or floats of 4 bytes. | Size times the entry's size. |
| 2 | `fn_p_stListSelect` (`AI/AIBase/List.c`), 0x004e1880 | A script's list selection writes through an unset pointer, or loses entries. | The work list on the stack gets its number of entries, but neither its table nor its maximum. The copy back takes the entries from behind the 8-byte structure. | The work list has a table of its own and the maximum of the list; only entries and number are copied back. |
| 3 | `fn_ucGetFieldAbsoluteAxisX`, `Y`, `Z` (`AI/AIGame/Fields.c`), 0x004fa110 | A script that reads one of the three fields crashes (address 0). All three lead to the same function. | The axes are asked for through NULL pointers. | Local vectors. |
| 4 | `CAM_fn_vRemindSpeed`, `Pos`, `Time` (`GAM/Actions/cineinfo.c`) | None in retail. Another C library may damage the camera's history. | `memcpy` with overlapping ranges. | `memmove`. |
| 5 | `GLI_vAdjustCameraToMirror` (`GLI/Camera.c`) | A mirror's rectangle is wrong where the left and top clip edges of the viewport differ. | The greatest y starts at the left edge, in both branches. | It starts at the top edge. |
| 6 | `fn_p_stReadAnalogJoystickMario` (`AI/AIGame/Procedu1.c`) | The "inverted pad" cheat gives the random pad. | The wrong entry of the cheat table is called. | The entry of the inverted pad. |
| 7 | `fn_p_stTractionFactorFunction` (`AI/AIGame/FuncRay2.c`), `fn_p_GetComputationFrequency` (`Functio1.c`), `SAV2_fn_xGetAValueAtIndex` (`GAM/GamSave2.c`) | A script gets a wrong number for a traction, a computation frequency, or an 8 or 16 bit value of a saved game. | Only the low 1 or 2 bytes of the 4-byte result are set. | The whole result is set. |
| 8 | `IPT_fn_vActualizeHistoric` (`Ipt/ipt_hist.c`) | None seen; reads behind a table every frame a pad is active. | The loop covers pad and joystick buttons, the flag table only the 32 of the pad. | Flag 0 past the table: not pressed, not released. |
| 9 | `Jingle::fs_vSynchronise` (`SND/sndcJingle.cpp`) | Crash or endless loop when a jingle's list ends after another was freed before. | The next list is read from the freed one. Its `delete` has put it into a pool that uses the same field, so the walk goes on through the freed lists. | The next list is read first. |
| 10 | `fn_vGotoSubMenu` (`GAM/GameMenu2D/DefineMenu2D.c`) | The fifth menu level overwrites `g_RecapMenuPage`. | The way back holds 4 pages, the test lets 5 in. | Room for 5. |
| 11 | `GAM_fn_vReadUbiIniFileForGame` (`GAM/specif/PC/LoadGame.c`) | A value of 256 characters or more in `ubi.ini` overruns the stack. | Four reads give 260 as the size of a 256-byte buffer. | 255, as the other reads. |
| 12 | `LUM_TestPosition` (`Ago/AGO.c`), `TestPositionOfCheapCharacter` (`AI/AIGame/ProcOptim.c`) | Writes behind the table when no entry is active and the distance limit lets it through. | "None found" is the index one past the end and is used without a test. | Tested. |
| 16 | `FUN_00494d40` calls in `GLI_vDrawWorldQuadOpt`, `GLI_vDrawWorldPlanarSprite`, `GLI_vDrawWorldOrthoPlanarSprite` (`GLI/Specif/PC_DrawObj.c`) | A sprite may apply the vertex changes of the object drawn before it a second time. | The flag that asks for it is the third argument; four calls pass two (retail: 0x00472f4d, 0x0047394e, 0x00473eb2, 0x0047408f), so it is what lies on the stack. | 0. To be compared once the game runs. |
| 17 | `fn_p_stVisualMaterialFunction`, `fn_p_stVisualMaterialProcedure` (`AI/AIGame`) | A script that asks for the highlight of a material gets a number and a colour from the stack. | `GLI_xGetMaterialSpecularCoef` is empty in the PC version (retail: 0x004dcd90, 0x004dcdb7). | It answers 0 and black. |
| 18 | `FUN_00494fb0` (`GLI/Specif/PC_DrawList.c`) | None seen: Direct3D gets lights with a random highlight colour, which it does not use. | The structure is a local that is never cleared; the fields a kind of light does not need keep what lay on the stack (retail: picture 287 of the title screen differs from run to run). | Cleared. |
| 19 | `CUnknownWav4::fv_bUnknown48` (`SND/sndcpcstaticsample.cpp`) | None in retail. Another compiler may reuse the memory: a sound is then read with a wrong sample size. | The block to fill keeps the address of a format that is a temporary and gone after the line (retail: 0x00428c33). | A local variable. |
| 20 | `CUnknownAdpcm1::FUN_00426410` (`SND/sndcunknownadpcm1.cpp`) | None in retail. Another C library may damage streamed sound. | The samples left over move to the front of their buffer with `memcpy`, the ranges overlap (retail: 0x00426be7); the branch before uses `memmove`. | `memmove`. |
| 21 | `AGO2_vCreatePart` and the creation of rain and snow (`Ago/AGO2.c`) | None seen; a random number in a field nobody reads. | Position and direction come as vectors of three numbers, cast to four; the fourth is what lies behind them on the stack. | Three are copied, the fourth is 0. |
| 22 | `HMU_fn_vFree` (`HMU/Scr/HMU_Mem.c`), called with an empty entry by `FUN_00487170` (`GLI/Specif/PC_DrawBuf.c`, retail: 0x004871fc) | None in retail, Windows refuses it. Another system crashes. | NULL is freed: the header in front of it, 0xfffffffc, goes to the system. | NULL is ignored. |
| 23 | `FUN_00464ce0` (`GAM/SnapShot.c`, retail: 0x00464d02) | None seen; letters of the picture format names in memory are overwritten. | The extension goes to the place it has in `SnapShot\Snap%04d.`, but the text is the shorter `SnapShot\*.`. | The place behind `*.`. |
| 24 | `CAM_fn_p_stComputeTargetWithTgtPerso` (`AI/AIGame/CAM_Fnct.c`, retail: 0x004f471e) | Crash when a script asks for the target of a camera that has none. | The answer is copied from address 0. | The zero vector. |
| 25 | `SCT_fn_vSendSectorWhereIAmToViewport` (`SCT/Sectdraw.c`, retail: 0x005022cc) | None seen; in the menu lights and characters are sorted out by a random number. | The culling results are only calculated outside the menu, but used in it as well. | "Partly visible": every object is tested. |
| 26 | `FUN_005051a0` (`Ipt/ipt_main.c`, retail: 0x005051f0) | None seen; the state of the first key is cleared at the start. | The loop over the pads and the mouse counts to 18, but starts at entry 2 of 19. | To the end of the array. |
| 27 | `fn_vCreateVertexBuffersOfFamilies` (`GAM/Initeng.c`, retail: 0x00443057) | None seen; an object that is not in the table reads the word behind it. | The loop compares the entry before it asks whether the table goes on. | The other order. |
| 28 | `FUN_00443fc0` (`GAM/specif/PC/Initeng.c`, retail: 0x004440f4) | None seen; after a change of level the fifth fixed viewport has a random near plane. | The near planes are kept for the players, 4 at most, but put back for the fifth viewport as well. | It is kept too. |
| 29 | `AGO3_TurningFistSmoke`, `AGO3_FistSmoke` (`Ago/AGO3.cpp`, retail: 0x004aa1ab, 0x004aa44f, 0x004aa4ff, 0x004aae0f, 0x004aaebb) | From the 51st puff on the smoke of one fist overwrites that of the other, or the memory behind the effect. | The next entry turns over at 64, as in the effect they were copied from; the table has 50 and is drawn with 50. | 50 everywhere. |
| 30 | Start of the program (`rm3/gameitf.c`, retail: 0x00401935) | "CompleteInstall" may count as missing. | The registry is asked with a size that was never set. | The size of the value. |
| 31 | `PostponedPlay::fs_pPopLast` (`SND/sndpostponedplay.hpp`, retail: 0x0040da6a) | None in retail. A sound that waits may lose its last command when playing it lets another wait; another compiler may drop its data. | The entry is freed before it is used. | Freed after. |
| 33 | `FUN_0048b1d0` (`GLI/Specif/PC_ShadowVol.c`, retail: 0x0048b1d0) | Crash or damaged stack when an object with more than 500 points throws a shadow volume. | One distance per point goes into a table for 500, without a test. | A table for the points of the object. |
| 34 | `fn_p_stSetCinemascopeRatio` (`AI/AIGame/ProcRay2.c`, retail: 0x004c9226) | None seen; every call by a script reports an error. | The `break` before `default` is missing. | It is there. |
| 38 | `DEMO_fn_vGetACompleteCharacterPosition` (`GAM/specif/PC/Demos.c`, retail: 0x0044df70+0xda) | None in retail; another compiler may lay something else behind the text. | While a demo plays, `CF:%4d` and a line feed, 9 bytes with the 0, go into a text of 8. In retail the ninth is the first byte of `stTranslation`, which is written afterwards. | Room for 16. |
| 39 | `ReadFromFlow` for a `bool` (`SND/sndvar.hpp`, retail: 0x0041ee51 in `CActorResData::fv_vReadFromFlow`) | None: the PC data never has the other byte order. | The number is turned round when it is read and then a second time where the `bool` lies, as 4 bytes: 3 bytes behind it are mixed up and the value is lost. | Turned round once. |
| 44 | `GLI_vReleaseColorBuffers` (`GLI/Specif/PC_DrawObj.c`, retail: 0x00486710) | None seen; only when a vertex buffer cannot be locked or there is no memory: a crash, or colour buffers that are never released. | The loop runs over the number of UV layers, not of colour buffers, and also when the colours have no buffers of their own. | The number of colour buffers, and nothing without them. |

## Open: a fix would change what the player sees, decided when the game runs

| # | Function (file) | What is wrong |
|---|---|---|
| 13 | `fn_p_stListSort` (`AI/AIBase/List.c`) | The best value is not reset for the next place, so only the first place is sorted; the others are swapped at random. Rayman 2 has it too. Scripts choose targets with it. |
| 14 | `FUN_0051c300` (`SPO/HieDraw.c:387`) | `!ulOptionFlags & 1` is meant as `!(ulOptionFlags & 1)`: with any other option set they are missing in mirrors. |
| 15 | `fn_xIntersectSegmentWithRepositioningSuperObject` (`SPO/HiePick.c:89`) | `!bits & 0x200` is always 0: the custom bit never excludes an object. |
| 32 | `AGO3_CustomRipple::Init` (`Ago/AGO3.cpp`, retail: 0x004afd29) | Only X of the direction is tested for 0 before the ripple starts: one that runs exactly along Y or Z is not drawn. Y and Z were probably meant as well. |
| 35 | `fn_lAToI` (`GAM/Basic.c`, retail: 0x00444e37) | The test for a text that is no number asks for a letter below '0' and above '9' at once and never reports one. Reporting it could stop the game where retail goes on with 0. |
| 36 | `HIE_fn_bSendSPOToFixViewport` (`SPO/HieDraw.c`, retail: 0x0051d05b) | Clipping is meant for objects with the flag 0x40000, but the test sets it (`ulFlags \|= 0x40000`): every object of the fixed viewport is clipped and keeps the flag. |
| 37 | `fn_xComputeAngleOfPerso` (`GAM/Actions/MSlight.c`, retail: 0x00461380) | The test that the cosine is not 0 asks for a value above and below the same limit at once and never holds: the angle is always 90 or -90 degrees, the arc tangent is never used. Lights that turn with a character point the wrong way. |
| 40 | `CBoolPtr::f_bWriteAccess` (`SND/sndcboolptr.cpp`, retail: 0x00436a65) | A sound script that writes a `bool` variable of operand kind 9 gets the answer from a byte of the stack that was never set: the highest byte of the object's address, 0 for an object on the main thread's stack, so the write is refused. The other pointer classes answer yes. The port always answers no. |
| 41 | `CBoolPtr::f_bWriteAccess` (`SND/sndcboolptr.cpp`, retail: 0x004369bc) | An output parameter that is a variable must be of the type `eChar` (4) instead of `eBool` (3), taken over from `CCharPtr`: a `bool` is refused, a `char` is written as a `bool`. |
| 42 | `f_bReadWriteAccess` of `CCharPtr`, `CIntPtr`, `CFloatPtr`, `CStringPtr` (`SND/sndc*ptr.cpp`, retail: 0x00435a55, 0x0043621f, 0x00435dd6, 0x0043666b) | An output parameter of a sound script that is a variable is never read: the function reports success and leaves the value as it was on the stack. `++`, `--` and the like on such a parameter start from a chance value. |
| 43 | `fs_vLogNotFloat`, `fs_vLogNotChar` (`SND/sndcproginstrs.cpp`, retail: `setne` at `fs_vLogNotChar`+0x48) | The logical not of a `float` or a `char` in a sound script says whether the value is something other than 0, the opposite of the one for `int` and `bool`. |

## Compared with Rayman 2 and not present

The pad button test (`IPT_fn_bAButtonPadJustPressed`) that took the wrong index in Rayman 2 is right here.
`tools/bugscan.py` lists candidates (69 on 2026-12-30, 66 files not analysed because they do not compile yet); all 69 were read.
