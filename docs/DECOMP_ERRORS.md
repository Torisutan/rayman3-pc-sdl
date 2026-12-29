# Errors of the decompilation

Found against the retail exe (`tools/ref/symbols.py`, `tools/ref/data.py`). "Fixed" names the port's commit or is empty.

| # | Where | Error | Evidence | Fixed |
|---|---|---|---|---|
| 1 | `AI/AIGame/Procedu1.c`, `a_stProcedureTable` entries +c28 (`fn_p_stSelectResolution`) and +c30 (`fn_p_stChangeBrightness`) | The ledger calls 0x004c47b0 `fn_p_stChangeBrightness`, but retail's table has it at the place of `fn_p_stSelectResolution`. The place of `fn_p_stChangeBrightness` holds 0x004b9730, a procedure that passes its parameter to an empty function (0x00401100). One of the two, names or order of the table, is wrong. | table at 0x005c20e0 and 0x005c20e8 | |
| 2 | `SND/sndcpcwavresobj.cpp`, `CUnknownWav7` | Retail's virtual table has an empty function (0x00433f80) as second entry, the source inherits `CWavResObj::fv_vExecCmd` (0x0041bca0): the class lacks an empty `fv_vExecCmd` of its own. | table at 0x00599134 | |
