#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FIL/FIL_Ini.h"
#include "FIL/Specif/path.h"

/* settings files: lines are "[section]" or "key=value", names compare without case, blanks around names and values do not count, a value
   in quotes loses them, only the first section of a name counts. Same results and same files as with the functions of Windows
   (tests/initest.c) */

/* What a line of an ini file is */
#define C_lIniOther    0
#define C_lIniSection  1
#define C_lIniKey      2

/* The whole file, ended by '\0' (*p_lSize without it); NULL when it cannot be read */
static char *fn_p_cReadIni(const char *szFileName, long *p_lSize)
{
    FILE *p_stFile = FIL_fn_p_stOpen(szFileName, "rb");
    char *d_cText;
    long  lSize;

    if (p_stFile == NULL)
        return NULL;
    fseek(p_stFile, 0, SEEK_END);
    lSize = ftell(p_stFile);
    fseek(p_stFile, 0, SEEK_SET);
    if (lSize < 0 || (d_cText = (char *)malloc((size_t)lSize + 1)) == NULL)
    {
        fclose(p_stFile);
        return NULL;
    }
    lSize = (long)fread(d_cText, 1, (size_t)lSize, p_stFile);
    fclose(p_stFile);
    d_cText[lSize] = '\0';
    *p_lSize = lSize;
    return d_cText;
}

/* Length of the line at p_cLine without its end; *p_p_cNext = next line */
static long fn_lLineLength(const char *p_cLine, const char *p_cEnd, const char **p_p_cNext)
{
    const char *p_cScan = p_cLine;

    while (p_cScan < p_cEnd && *p_cScan != '\n')
        p_cScan++;
    *p_p_cNext = (p_cScan < p_cEnd) ? p_cScan + 1 : p_cEnd;
    if (p_cScan > p_cLine && p_cScan[-1] == '\r')
        p_cScan--;
    return (long)(p_cScan - p_cLine);
}

static void fn_vTrim(const char **p_p_cText, long *p_lLength)
{
    while (*p_lLength > 0 && (**p_p_cText == ' ' || **p_p_cText == '\t'))
    {
        (*p_p_cText)++;
        (*p_lLength)--;
    }
    while (*p_lLength > 0 && ((*p_p_cText)[*p_lLength - 1] == ' ' || (*p_p_cText)[*p_lLength - 1] == '\t'))
        (*p_lLength)--;
}

/* What the line is; its section name, or its key name and value */
static long fn_lParseIniLine(const char *p_cLine, long lLength,
                                const char **p_p_cName, long *p_lName,
                                const char **p_p_cValue, long *p_lValue)
{
    long lChar;

    fn_vTrim(&p_cLine, &lLength);
    if (lLength > 0 && p_cLine[0] == '[')
    {
        for (lChar = 1; lChar < lLength && p_cLine[lChar] != ']'; lChar++)
            ;
        *p_p_cName = p_cLine + 1;
        *p_lName   = lChar - 1;
        fn_vTrim(p_p_cName, p_lName);
        return C_lIniSection;
    }
    for (lChar = 0; lChar < lLength && p_cLine[lChar] != '='; lChar++)
        ;
    if (lChar == lLength || p_cLine[0] == ';')
        return C_lIniOther;

    *p_p_cName  = p_cLine;
    *p_lName    = lChar;
    fn_vTrim(p_p_cName, p_lName);
    *p_p_cValue = p_cLine + lChar + 1;
    *p_lValue   = lLength - lChar - 1;
    fn_vTrim(p_p_cValue, p_lValue);
    if ( *p_lValue >= 2 && ((*p_p_cValue)[0] == '"' || (*p_p_cValue)[0] == '\'')
      && (*p_p_cValue)[*p_lValue - 1] == (*p_p_cValue)[0] )
    {
        (*p_p_cValue)++;
        *p_lValue -= 2;
    }
    return C_lIniKey;
}

/* Name of lLength characters equal to szName, without case */
static int fn_bSameName(const char *p_cName, long lLength, const char *szName)
{
    long lChar;

    for (lChar = 0; lChar < lLength; lChar++)
    {
        if (szName[lChar] == '\0')
            return 0;
        if (tolower((unsigned char)p_cName[lChar]) != tolower((unsigned char)szName[lChar]))
            return 0;
    }
    return szName[lLength] == '\0';
}

/* cut to fit; the value of the key, or the default without its trailing blanks; the characters copied */
unsigned long FIL_fn_ulGetProfileString(const char *szSection, const char *szKey, const char *szDefault, char *szReturn, unsigned long ulSize, const char *szFileName)
{
    char       *d_cText;
    const char *p_cLine, *p_cNext, *p_cEnd, *p_cName, *p_cValue;
    const char *p_cResult = szDefault;
    long        lSize = 0, lLength, lName, lValue, lType;
    long        lResult = (long)strlen(szDefault);
    int         bInSection = 0;

    while (lResult > 0 && szDefault[lResult - 1] == ' ')
        lResult--;
    d_cText = fn_p_cReadIni(szFileName, &lSize);
    p_cLine = (d_cText != NULL) ? d_cText : "";
    for (p_cEnd = p_cLine + lSize; p_cLine < p_cEnd; p_cLine = p_cNext)
    {
        lLength = fn_lLineLength(p_cLine, p_cEnd, &p_cNext);
        lType = fn_lParseIniLine(p_cLine, lLength, &p_cName, &lName, &p_cValue, &lValue);
        if (lType == C_lIniSection)
        {
            if (bInSection)
                break;
            bInSection = fn_bSameName(p_cName, lName, szSection);
        }
        else if (lType == C_lIniKey && bInSection && fn_bSameName(p_cName, lName, szKey))
        {
            p_cResult = p_cValue;
            lResult = lValue;
            break;
        }
    }
    if ((unsigned long)lResult > ulSize - 1)
        lResult = (long)ulSize - 1;
    memmove(szReturn, p_cResult, (size_t)lResult);      /* the default may be the buffer itself */
    szReturn[lResult] = '\0';
    free(d_cText);
    return (unsigned long)lResult;
}

long FIL_fn_lGetProfileInt(const char *szSection, const char *szKey, long lDefault, const char *szFileName)
{
    char szValue[30];

    if (!FIL_fn_ulGetProfileString(szSection, szKey, "", szValue, sizeof(szValue), szFileName))
        return lDefault;
    return (long)strtoull(szValue, NULL, szValue[0] == '0' && tolower((unsigned char)szValue[1]) == 'x' ? 16 : 10);
}

/* lLength characters inserted into the text at lPos */
static int fn_bInsertText(struct FIL_tdstIniText_ *p_stText, long lPos, const char *p_cText, long lLength)
{
    if (p_stText->lLength + lLength + 1 > p_stText->lCapacity)
    {
        long  lCapacity = (p_stText->lLength + lLength + 1) * 2;
        char *d_cNew    = (char *)realloc(p_stText->d_cText, (size_t)lCapacity);

        if (d_cNew == NULL)
            return 0;
        p_stText->d_cText   = d_cNew;
        p_stText->lCapacity = lCapacity;
    }
    memmove(p_stText->d_cText + lPos + lLength, p_stText->d_cText + lPos, (size_t)(p_stText->lLength - lPos));
    memcpy(p_stText->d_cText + lPos, p_cText, (size_t)lLength);
    p_stText->lLength += lLength;
    return 1;
}

#define FIL_M_bAppendText(p_stTo, p_cFrom, lFrom) \
    fn_bInsertText((p_stTo), (p_stTo)->lLength, (p_cFrom), (lFrom))

/* Line end of the lines written here, whatever the file uses */
#define C_szIniEol  "\r\n"
#define C_lIniEol   2

/* a last line without a line end gets one, and loses the blanks behind it */
static int fn_bEndLastLine(struct FIL_tdstIniText_ *p_stText)
{
    if (p_stText->lLength == 0 || p_stText->d_cText[p_stText->lLength - 1] == '\n')
        return 1;
    while (p_stText->lLength > 0 && (p_stText->d_cText[p_stText->lLength - 1] == ' ' || p_stText->d_cText[p_stText->lLength - 1] == '\t'))
        p_stText->lLength--;
    return fn_bInsertText(p_stText, p_stText->lLength, C_szIniEol, C_lIniEol);
}

/* "key=value" and a line end inserted at lPos, after a line end of its own if the text there has none */
static int fn_bInsertKey(struct FIL_tdstIniText_ *p_stText, long lPos, const char *p_cKey, long lKey,
                            const char *szValue)
{
    long lValue = (long)strlen(szValue);
    int  bOk    = 1;

    if (lPos > 0 && p_stText->d_cText[lPos - 1] != '\n')
    {
        bOk  = fn_bInsertText(p_stText, lPos, C_szIniEol, C_lIniEol);
        lPos += C_lIniEol;
    }
    bOk = bOk && fn_bInsertText(p_stText, lPos, p_cKey, lKey);
    lPos += lKey;
    bOk = bOk && fn_bInsertText(p_stText, lPos++, "=", 1);
    bOk = bOk && fn_bInsertText(p_stText, lPos, szValue, lValue);
    lPos += lValue;
    return bOk && fn_bInsertText(p_stText, lPos, C_szIniEol, C_lIniEol);
}

/* the file is written again line by line: the key keeps its spelling and gets the new value (without one it is dropped), a new one goes behind
   the section's last key, a new section to the end */
int FIL_fn_bWriteProfileString(const char *szSection, const char *szKey,
                                           const char *szValue, const char *szFileName)
{
    struct FIL_tdstIniText_ stText = { NULL, 0, 0 };
    char       *d_cText;
    const char *p_cLine, *p_cNext, *p_cEnd, *p_cName, *p_cValue;
    long        lSize = 0, lLength, lName, lValue, lType, lInsertPos = 0;
    int         bInSection = 0, bSectionSeen = 0, bDone = 0, bOk = 1, bAdd;
    FILE       *p_stFile;

    if (szSection == NULL)
        return 0;
    bAdd = (szKey != NULL && szValue != NULL);

    d_cText = fn_p_cReadIni(szFileName, &lSize);
    p_cLine = (d_cText != NULL) ? d_cText : "";
    p_cEnd  = p_cLine + lSize;

    for (; p_cLine < p_cEnd && bOk; p_cLine = p_cNext)
    {
        lLength = fn_lLineLength(p_cLine, p_cEnd, &p_cNext);
        lType = fn_lParseIniLine(p_cLine, lLength, &p_cName, &lName, &p_cValue, &lValue);
        if (lType == C_lIniSection)
        {
            if (bInSection && bAdd && !bDone)
            {
                bOk  = fn_bInsertKey(&stText, lInsertPos, szKey, (long)strlen(szKey), szValue);
                bDone = 1;
            }
            bInSection = !bSectionSeen && fn_bSameName(p_cName, lName, szSection);
            bSectionSeen |= bInSection;
            if (bInSection && szKey == NULL)
                continue;                       /* the whole section goes */
        }
        else if (bInSection)
        {
            if (szKey == NULL)
                continue;
            if (lType == C_lIniKey && !bDone && fn_bSameName(p_cName, lName, szKey))
            {
                bDone = 1;
                if (szValue != NULL)
                {
                    /* only the value changes: the text up to '=', the blanks after the old
                       value and the line end stay (a last line without one gets it below) */
                    long lEqual = 0, lValueEnd = lLength;

                    while (p_cLine[lEqual] != '=')
                        lEqual++;
                    while (lValueEnd > lEqual + 1 && (p_cLine[lValueEnd - 1] == ' ' || p_cLine[lValueEnd - 1] == '\t'))
                        lValueEnd--;
                    bOk = FIL_M_bAppendText(&stText, p_cLine, lEqual + 1)
                       && FIL_M_bAppendText(&stText, szValue, (long)strlen(szValue))
                       && FIL_M_bAppendText(&stText, p_cLine + lValueEnd, (long)(p_cNext - p_cLine - lValueEnd));
                    lInsertPos = stText.lLength;
                }
                continue;
            }
        }
        bOk = bOk && FIL_M_bAppendText(&stText, p_cLine, (long)(p_cNext - p_cLine));
        if (bInSection && lType != C_lIniOther)
            lInsertPos = stText.lLength;
    }
    if (bOk && bInSection && bAdd && !bDone)
    {
        if (lInsertPos == stText.lLength)
        {
            bOk = fn_bEndLastLine(&stText);
            lInsertPos = stText.lLength;
        }
        bOk = bOk && fn_bInsertKey(&stText, lInsertPos, szKey, (long)strlen(szKey), szValue);
    }
    if (bOk && !bSectionSeen && bAdd)
    {
        bOk = fn_bEndLastLine(&stText);
        bOk = bOk && FIL_M_bAppendText(&stText, "[", 1)
                  && FIL_M_bAppendText(&stText, szSection, (long)strlen(szSection))
                  && FIL_M_bAppendText(&stText, "]", 1)
                  && FIL_M_bAppendText(&stText, C_szIniEol, C_lIniEol)
                  && fn_bInsertKey(&stText, stText.lLength, szKey, (long)strlen(szKey), szValue);
    }
    /* Win32 ends the file it rewrites with a line end, even when nothing else changed */
    bOk = bOk && fn_bEndLastLine(&stText);
    free(d_cText);

    if (bOk)
    {
        p_stFile = FIL_fn_p_stOpen(szFileName, "wb");
        bOk = (p_stFile != NULL);
        if (bOk)
        {
            bOk = fwrite(stText.d_cText, 1, (size_t)stText.lLength, p_stFile) == (size_t)stText.lLength;
            bOk = (fclose(p_stFile) == 0) && bOk;
        }
    }
    free(stText.d_cText);
    return bOk;
}
