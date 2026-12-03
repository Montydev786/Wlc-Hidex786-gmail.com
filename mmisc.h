/* mmisc.h - window-look-changer bridge and autostart (custom cursor + keyboard assist were removed) */

/* ---------- Window Look Changer bridge (the v2 skin app) ---------- */
static void SkinBridge(void) {
    HWND w = FindWindowW(L"WLCMain", NULL);
    WritePrivateProfileStringW(L"cfg", L"theme", S_theme, g_ini);
    WrI(L"alpha", g.wlAlpha * 255 / 100); WrI(L"sys", g.wlAll); WrI(L"auto", g.wlOn);
    if (g.wlOn) {
        if (!w) {
            wchar_t p[MAX_PATH]; wcscpy(p, g_dir); wcscat(p, L"WindowLookChanger.exe");
            if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) ShellExecuteW(NULL, L"open", p, L"/bg", g_dir, SW_HIDE);
        } else PostMessageW(w, WM_APP + 3, 0, 0);   /* = WM_RELOAD in the skinner */
    } else if (w) PostMessageW(w, WM_QUITAPP, 0, 0);
}
static void OpenSkinUi(void) {
    HWND w = FindWindowW(L"WLCMain", NULL);
    if (w) PostMessageW(w, WM_SHOWAPP, 0, 0);
    else { wchar_t p[MAX_PATH]; wcscpy(p, g_dir); wcscat(p, L"WindowLookChanger.exe"); ShellExecuteW(NULL, L"open", p, NULL, g_dir, SW_SHOWNORMAL); }
}

/* ---------- autostart ---------- */
static void SetAutostart(int on) {
    HKEY k; wchar_t me[MAX_PATH], cmd[MAX_PATH + 8];
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, NULL, 0, KEY_WRITE, NULL, &k, NULL) != ERROR_SUCCESS) return;
    if (on) {
        GetModuleFileNameW(NULL, me, MAX_PATH); _snwprintf(cmd, MAX_PATH + 7, L"\"%ls\" /bg", me); cmd[MAX_PATH + 7] = 0;
        RegSetValueExW(k, L"MontyShell", 0, REG_SZ, (const BYTE *)cmd, (DWORD)((wcslen(cmd) + 1) * sizeof(wchar_t)));
    } else RegDeleteValueW(k, L"MontyShell");
    RegCloseKey(k);
}
