/*
  Registers Legacy Notepad as a text editor and opens the Windows Default Apps page.
  Windows only lists registered apps there, and only the user can pick the default.
*/

#include "defaultapp.h"
#include "core/globals.h"
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>

static void WriteString(const std::wstring &key, const wchar_t *name, const std::wstring &value)
{
    RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), name, REG_SZ, value.c_str(),
                    static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
}

static void RegisterApp()
{
    wchar_t exe[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return;

    const std::wstring quotedExe = L"\"" + std::wstring(exe) + L"\"";
    const std::wstring progId = L"LegacyNotepad.TextFile";
    const std::wstring progKey = L"Software\\Classes\\" + progId;
    const std::wstring capabilities = L"Software\\LegacyNotepad\\Capabilities";

    WriteString(progKey, nullptr, L"Text Document");
    WriteString(progKey + L"\\DefaultIcon", nullptr, quotedExe + L",0");
    WriteString(progKey + L"\\shell\\open\\command", nullptr, quotedExe + L" \"%1\"");
    WriteString(capabilities, L"ApplicationName", L"Legacy Notepad");
    WriteString(capabilities, L"ApplicationDescription", L"A fast, lightweight text editor.");
    WriteString(capabilities, L"ApplicationIcon", quotedExe + L",0");
    for (const wchar_t *ext : {L".txt", L".log", L".ini", L".inf", L".cfg", L".conf", L".md"})
        WriteString(capabilities + L"\\FileAssociations", ext, progId);
    WriteString(L"Software\\RegisteredApplications", L"Legacy Notepad", capabilities);
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
}

void HelpSetDefaultApp()
{
    RegisterApp();
    ShellExecuteW(g_hwndMain, L"open", L"ms-settings:defaultapps?registeredAppUser=Legacy%20Notepad",
                  nullptr, nullptr, SW_SHOWNORMAL);
}
