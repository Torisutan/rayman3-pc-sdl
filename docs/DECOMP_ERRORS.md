# Errors of the decompilation

Found against the retail exe (`tools/ref/symbols.py`, `tools/ref/data.py`). Places where the
source differs from retail; bugs retail has itself are in [BUGS.md](BUGS.md). "Port": corrected here or not. Checked against the
decompilation at 95a8445 (rows 1 to 6 are still in it); every row is looked at again when a newer one is taken over.

| # | Where | Error | Evidence | Port |
|---|---|---|---|---|
| 1 | `AI/AIGame/Procedu1.c`, `a_stProcedureTable` entries +c28 (`fn_p_stSelectResolution`) and +c30 (`fn_p_stChangeBrightness`) | The ledger calls 0x004c47b0 `fn_p_stChangeBrightness`, but retail's table has it at the place of `fn_p_stSelectResolution`. The place of `fn_p_stChangeBrightness` holds 0x004b9730, a procedure that passes its parameter to an empty function (0x00401100). One of the two, names or order of the table, is wrong. | table at 0x005c20e0 and 0x005c20e8 | open |
| 2 | `SND/Specif/sndcpcwavresobj.cpp`, `CPCSilentWavResObj` | Retail's virtual table has an empty function (0x00433f80) as second entry, the source inherits `CWavResObj::fv_vExecCmd` (0x0041bca0): the class lacks an empty `fv_vExecCmd` of its own. | table at 0x00599134 | open |
| 3 | `Ipt/ipt_main.c`, `IPT_g_ulPadAndJoyButtonFlag` | 16 entries, retail has 32 (1 to 0x80000000). The loops of the source go to 32. | 0x005c5888 | corrected |
| 4 | `Ipt/ipt_main.c`, `IPT_g_hScriptPadValue` | 61 entries, retail has 86: `JoyButton17` to `JoyButton31`, nine mouse names, `--Last--`. Without the last one the search for a name does not end. | 0x005c55d8 | corrected |
| 5 | `PLD/pld_call.c`, `g_stStructArray` | 228 entries, retail has 242. The level loader takes the sizes of its structures from it. | 0x005c0700, `g_ulEngineClass` follows at 0x005c08e4 | corrected |
| 6 | `AI/AIGame/Procedu1.c`, `Procedur.c`, `GAM/Clock.c` | `PRF_C_lMaxNbCheatCodeVariable` is 3, in `GAM/Input.c` 4; entry 3 is used. | `a_p_fnCheatCodeFonction`, 0x005be6f4 | corrected |
| 7 | `SND/maplay.hpp`, `Obuffer` | `append(channel, sample)` is missing: retail has it inline in `compute_pcm_samples`. It stores `float` without clipping, positions in bytes. With the library's own header the sound would be cut to 16 bits. Retail does not multiply by `scalefactor` (32768) either; with it every sample would be clipped. | 0x0043b540, 0x0043b5f9 | in `tools/ref/libs.py` |
| 8 | `SPO/HieDraw.c`, `HIE_fn_vSendCharacterToViewport` (draft) | `MAT_fn_xGetMaxScale` is called without a declaration: its `float` is taken for an `int`, the radius for choosing a character's lights is rubbish. | 0x0051c916 multiplies the returned float | corrected (declared in the header) |
| 9 | `Ipt/ipt_main.c`, `IPT_fn_vPauseAllConstantFFBEffectForAllDevices` | Calls `INO_fn_vPauseAllFFBEffectForAllDevice` without the time it takes. | 0x00505f90 is a jump: the argument is still in its place | corrected |
| 10 | `GLI/Specif/PC_Surface.c`, `GLI_ucIsTextureFormatSupported` | Returns `BOOL`; the callers in retail test one byte (`test al, al`). | 0x00471b61 | `unsigned char` |
| 11 | `GLI/matstack.c`, `g_aDEF_stMatrixStack` | One matrix instead of 100: setting up the stack overwrites the variables behind it. | 0x007eba40 to 0x007edb10 | `GLI_C_lMaxMatrixInStack` |
| 12 | `TXT/DisplayText.c`, `g_ListOfFonts` | Two fonts instead of ten. | 0x00795060 to 0x007a0b54 | ten |
| 13 | `DAT_007e5adc`, `DAT_007e5ad8` (`GLI`) | Variables of their own, but they are `GLI_g_stCaps.ulMaxStreams` and `.fRefreshRate`. The first stays 0: no vertex buffer with several textures is built, the world is dark and lacks parts. | inside 0x007e5aa0 | the fields |
| 14 | `DAT_00637d98` (`GLI/Specif/PC_ShadowVol.c`) | The same address as `GLI_g_ulDynShadowCpt`: one is counted up, the other reset, so shadows end after a while. | 0x00637d98 | one variable |
| 15 | `DAT_007d83a8` (`GLI/Specif/PC_DisplayMode.c`) | It is `g_stEngineStructure.hDrawSem`; the wait is for a semaphore that does not exist. | inside 0x007d7dc0 | the field |
| 16 | `DAT_007a86c8` (`GAM/GameMenu2D/DefineMenu2D.c`) | It is `g_aBinDataForMenu[106].hText`; the text is always number 0. | inside 0x007a8520 | the element |
| 17 | `INO_PC_ucShiftDown`, `ucCtrlDown`, `ucAltDown`, `ucCapsOn` (`Ino/Specif/PC_INO.c`) | They are elements `VK_SHIFT` to `VK_CAPITAL` of `INO_PC_aucToAsciiKeyState`; typing never sees shift. | 0x00782890 to 0x00782894 | the elements |
| 18 | `Ipt/ipt_main.c`, `IPT_fn_vStopAllConstantFFBEffectForAllDevices` | As 9: calls `INO_fn_vStopAllFFBEffectForAllDevice` without the time. | 0x00505f40 is a jump: the argument is still in its place | corrected |
| 19 | `fn_p_GetEventsAddress`, `fn_p_GetA3dGENERAL`, `MJ_JFFTXT_vAddText3D`, `CAM_fn_cSendSegmentInDynamicWorld`, `SECT_fn_xSendStaticLightsToViewportForChar`, `fn_vComputeFinalFrameMatrixForInterAnim` | The last parameters, which the functions do not read, are missing; every caller passes them. | the calls, `tools/ref/calls.py` | added |
| 20 | `Mat/MatPriv.h`, `MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer` | A second version of the product in `matsp.c` under the same name, column 2 summed in another order. Retail has one; which one a call gets depends on compiler and linker. | 0x00589b30, called by the rotations, too | one version, in the header |
| 21 | `fmn/filemng.c`, `FMN_SCE_ConvertPath2DVD` | A second copy of `fn_vFreeTransitionAllocatedMemory` under a name of the PS2 version; without a caller, and it returns nothing where a text is declared. | 0x0045d940 has both names; its only call, 0x004446ec, frees the transition | removed |
| 22 | `gs_szActorBankName` (`PLD/pld_call.c`), now `gs_szActorBankName` | Has the 2 bytes of its text "I"; the number of the actor is written behind it, up to 5 bytes in all, over the next variable. | 0x005c08e8, 8 bytes free | 8 bytes |

Lists the tools write, not repeated here: symbols under another name (`build/ref/missing.txt`, `conflicts.txt`), retail data the source
has no variable for (`build/ref/gaps.txt`).
