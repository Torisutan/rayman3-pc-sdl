#include <windows.h>
#include <stdlib.h>
#include "SND/sndresdata.hpp"

using namespace usnd;

enum teCharType { E_None, E_Digit, E_UpperCase, E_LowerCase };

static const teCharType gs_d_eCharTypes[256] =
{
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_Digit, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_UpperCase, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None, E_None,
    E_None, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase, E_LowerCase
};

static unsigned int fn_uiReadHexa(const char *cz_Hexa)
{
    unsigned int ui_Value = 0;

    for (;; cz_Hexa++)
    {
        switch (gs_d_eCharTypes[(unsigned char)*cz_Hexa])
        {
        case E_None:
            return ui_Value;
        case E_Digit:
            ui_Value = (ui_Value << 4) + *cz_Hexa - '0';
            break;
        case E_UpperCase:
            ui_Value = (ui_Value << 4) + *cz_Hexa - 'A' + 10;
            break;
        case E_LowerCase:
            ui_Value = (ui_Value << 4) + *cz_Hexa - 'a' + 10;
            break;
        }
    }
}

bool usnd::CUUID::f_bSetIdFromString(const char *cz_Id)
{
    if (cz_Id[8] == '-' && cz_Id[13] == '-' && cz_Id[18] == 0)
    {
        m_uiHighWord = fn_uiReadHexa(cz_Id);
        m_uiLowWord = (fn_uiReadHexa(cz_Id + 9) << 16) + fn_uiReadHexa(cz_Id + 14);
        return true;
    }
    return false;
}

CUUID usnd::CUUID::ms_NULL(0, 0);

/* the processor's clock cycles since it was started */
static unsigned __int64 PC_fn_ui64GetCycles(void)
{
#if defined(_MSC_VER) && _MSC_VER < 1300
    unsigned int a2_uiCycles[2];

    __asm rdtsc
    __asm mov a2_uiCycles[0], eax
    __asm mov a2_uiCycles[4], edx
    return *(unsigned __int64 *)a2_uiCycles;
#elif defined(_MSC_VER)
    return __rdtsc();
#else
    return __builtin_ia32_rdtsc();
#endif
}

void usnd::CUUID::f_vGenerate(void)
{
    static bool s_bFirst = true;
    FILETIME st_Time;

    m_uiLowWord = (unsigned int)PC_fn_ui64GetCycles();
    if (s_bFirst)
    {
        srand((unsigned int)(PC_fn_ui64GetCycles() >> 32));
        s_bFirst = false;
    }

    unsigned int uiRand = rand();

    GetSystemTimeAsFileTime(&st_Time);
    m_uiHighWord = ((st_Time.dwLowDateTime >> 19) & 0x1F0) | (st_Time.dwHighDateTime << 13) | (uiRand & 0xF);
    if (!m_uiHighWord)
        m_uiHighWord = 1;
    if (!m_uiLowWord)
        m_uiLowWord = 1;
}

usnd::CUUID::CUUID(void)
{
}

usnd::CUUID::CUUID(const CUUID &ro_Id) : m_uiHighWord(ro_Id.m_uiHighWord), m_uiLowWord(ro_Id.m_uiLowWord)
{
}

void usnd::CUUID::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ro_Flow.fv_uiRead(&m_uiHighWord, 4, 1);
    ro_Flow.fv_uiRead(&m_uiLowWord, 4, 1);
}

void usnd::CUUID::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_uiHighWord);
    WriteToFlow(ro_Flow, m_uiLowWord);
}
