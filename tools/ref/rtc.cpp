/* Linked into a build with -DR3_RTC=ON: what /RTC1 finds (variables used before they are set, writes around arrays, lost bits
   in conversions) goes into the file that tools/ref/run.py names, with the calling functions. The game goes on. */
#include <rtcapi.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static int __cdecl fn_iReport(int iType, const wchar_t *szFile, int iLine, const wchar_t *szModule, const wchar_t *szFormat, ...)
{
    static volatile LONG lInside;
    const char *szLog = getenv("COE_LOG_FILE");
    FILE *pFile;
    void *a_pvCaller[16];
    int i, n;
    va_list Arguments;

    if (szLog && InterlockedExchange(&lInside, 1) == 0)
    {
        pFile = fopen(szLog, "a");
        if (pFile)
        {
            fprintf(pFile, "ERROR: RuntimeCheck: ");
            va_start(Arguments, szFormat);
            vfwprintf(pFile, szFormat, Arguments);
            va_end(Arguments);
            n = CaptureStackBackTrace(1, 16, a_pvCaller, NULL);
            fprintf(pFile, "\nstack");
            for (i = 0; i < n; i++)
                fprintf(pFile, " %08lx", (unsigned long)a_pvCaller[i]);
            fprintf(pFile, "\n\n");
            fclose(pFile);
        }
        InterlockedExchange(&lInside, 0);
    }
    return 0;
}

static _RTC_error_fnW gs_pfnBefore = _RTC_SetErrorFuncW(fn_iReport);
