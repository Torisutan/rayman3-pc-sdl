/* Linked into a build with -DR3_UBSAN=ON: undefined behaviour that clang's checks find goes into the file that tools/ref/run.py names,
   each place once, with the calling functions. The game goes on.

   The runtime that comes with Visual Studio is only for 64 bits; these are the functions of clang's "minimal runtime". */
#include <windows.h>
#include <intrin.h>
#include <stdio.h>
#include <stdlib.h>

static void fn_vReport(const char *szWhat, void *pvPlace)
{
    static void *s_a_pvSeen[4096];
    static volatile LONG s_lNbSeen, s_lInside;
    const char *szLog;
    FILE *pFile;
    void *a_pvCaller[16];
    LONG i, n = s_lNbSeen;

    for (i = 0; i < n; i++)
        if (s_a_pvSeen[i] == pvPlace)
            return;
    if (n >= 4096 || InterlockedExchange(&s_lInside, 1))
        return;
    s_a_pvSeen[n] = pvPlace;
    s_lNbSeen = n + 1;
    szLog = getenv("COE_LOG_FILE");
    pFile = szLog ? fopen(szLog, "a") : NULL;
    if (pFile)
    {
        n = CaptureStackBackTrace(2, 16, a_pvCaller, NULL);
        fprintf(pFile, "ERROR: RuntimeCheck: %s\nstack %08lx", szWhat, (unsigned long)pvPlace);
        for (i = 0; i < n; i++)
            if (a_pvCaller[i] != pvPlace)
                fprintf(pFile, " %08lx", (unsigned long)a_pvCaller[i]);
        fprintf(pFile, "\n\n");
        fclose(pFile);
    }
    InterlockedExchange(&s_lInside, 0);
}

#define M_Handler(name) \
    __declspec(noinline) void __ubsan_handle_##name##_minimal(void) { fn_vReport(#name, _ReturnAddress()); }

M_Handler(type_mismatch)
M_Handler(alignment_assumption)
M_Handler(add_overflow)
M_Handler(sub_overflow)
M_Handler(mul_overflow)
M_Handler(negate_overflow)
M_Handler(divrem_overflow)
M_Handler(shift_out_of_bounds)
M_Handler(out_of_bounds)
M_Handler(local_out_of_bounds)
M_Handler(builtin_unreachable)
M_Handler(missing_return)
M_Handler(vla_bound_not_positive)
M_Handler(float_cast_overflow)
M_Handler(load_invalid_value)
M_Handler(invalid_builtin)
M_Handler(nonnull_arg)
M_Handler(nonnull_return)
M_Handler(pointer_overflow)
M_Handler(function_type_mismatch)
