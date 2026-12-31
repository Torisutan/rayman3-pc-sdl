#include <windows.h>
#include <string.h>
#include "AI/AIGame/Specif/PC_URL.h"

/* the default value of a key */
static LONG GetRegKey(HKEY hKey, LPCTSTR szSubKey, LPTSTR szData)
{
    HKEY hSubKey;
    LONG lResult = RegOpenKeyEx(hKey, szSubKey, 0, KEY_QUERY_VALUE, &hSubKey);

    if (lResult == ERROR_SUCCESS)
    {
        long lSize = MAX_PATH;
        TCHAR szValue[MAX_PATH];

        RegQueryValue(hSubKey, NULL, szValue, &lSize);
        lstrcpy(szData, szValue);
        RegCloseKey(hSubKey);
    }
    return lResult;
}

/* with the browser itself if Windows cannot open it: the command of the .htm files, the address in place of its "%1" */
void GotoURL(const char *url)
{
    char key[MAX_PATH + MAX_PATH];
    HINSTANCE hinst = ShellExecute(NULL, "open", url, NULL, NULL, SW_SHOW);

    if ((UINT)hinst <= HINSTANCE_ERROR)
    {
        if (GetRegKey(HKEY_CLASSES_ROOT, ".htm", key) == ERROR_SUCCESS)
        {
            lstrcat(key, "\\shell\\open\\command");
            if (GetRegKey(HKEY_CLASSES_ROOT, key, key) == ERROR_SUCCESS)
            {
                char *pos;

                pos = strstr(key, "\"%1\"");
                if (pos == NULL)
                {
                    pos = strstr(key, "%1");
                    if (pos == NULL)
                        pos = key + lstrlen(key) - 1;
                    else
                        *pos = '\0';
                }
                else
                    *pos = '\0';

                lstrcat(pos, " ");
                lstrcat(pos, url);
                WinExec(key, SW_SHOW);
            }
        }
    }
}

/* with the program Windows has for it, without a window of its own */
void AI_fn_vOpenFile(const char *_szFile)
{
    ShellExecute(NULL, NULL, _szFile, NULL, NULL, SW_HIDE);
}
