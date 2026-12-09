/* mmisc.h - custom cursor, keyboard assist signal, window-look-changer bridge, autostart */

/* ---------- window look changer: runs inside the shell now ---------- */
static void TiGlobals(void) {
    int i; g_tiAlign = g.tiAlign; g_dragMax = g.tiDragMax; g_dragRestore = g.tiDragRestore; g_pinTri = g.tiPinTri;
    for (i = 0; i < 7; i++) g_hovCol[i] = (COLORREF)(&g.hv0)[i];
}
static void SkinBridge(void) {
    int i; TiGlobals();
    g_auto = g.wlOn; g_sysApply = g.wlAll; g_alpha = g.wlAlpha * 255 / 100; if (g_alpha > 255) g_alpha = 255;
    for (i = 0; i < g_nskins; i++) SkinAlpha(g_skins[i]);
    if (!g.wlOn) SkinRemoveAll();
    ApplyLookAll();
}
static void OpenSkinUi(void) { if (g_main) { ShowWindow(g_main, SW_SHOWNORMAL); SetForegroundWindow(g_main); InvalidateRect(g_main, NULL, TRUE); } }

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

/* ---------- About / support (first run and every 15 days) ---------- */
#define URL_GH  L"https://github.com/monty786-dev/Winlator-Wine-Look-changer-Win4Wine-Android-"
#define URL_GH2 L"https://github.com/monty786-dev/Winlator-Files-Application"
static HWND g_about; static HBITMAP g_authBmp; static int g_authW, g_authH, g_authTried;
static void LoadAuthor(void) {                 /* author.png is embedded from the repository's assets folder */
    HRSRC r; HGLOBAL hg; DWORD sz, wr; void *p; wchar_t tmp[MAX_PATH]; HANDLE f;
    if (g_authTried) return; g_authTried = 1;
    r = FindResourceW(NULL, MAKEINTRESOURCEW(2), RT_RCDATA); if (!r) return;
    hg = LoadResource(NULL, r); sz = SizeofResource(NULL, r); p = hg ? LockResource(hg) : NULL; if (!p || !sz) return;
    wcscpy(tmp, g_dir); wcscat(tmp, L"author.tmp.png");
    f = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL); if (f == INVALID_HANDLE_VALUE) return;
    WriteFile(f, p, sz, &wr, NULL); CloseHandle(f);
    g_authBmp = LoadPngMax(tmp, &g_authW, &g_authH, 256); DeleteFileW(tmp);
}
static LRESULT CALLBACK AboutProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps; RECT rc, q, band; HDC dc = BeginPaint(h, &ps); int y; GetClientRect(h, &rc);
        FillRectC(dc, 0, 0, rc.right, rc.bottom, P.panel);
        SetRect(&band, 0, 0, rc.right, ScaleI(104)); FillRectC(dc, 0, 0, rc.right, band.bottom, P.acc);
        if (g_authBmp) { RECT av; int d = ScaleI(80); HRGN rg; SetRect(&av, rc.right - d - 18, 12, rc.right - 18, 12 + d); rg = CreateEllipticRgn(av.left, av.top, av.right, av.bottom); SelectClipRgn(dc, rg); DrawBmp(dc, g_authBmp, g_authW, g_authH, &av, 0); SelectClipRgn(dc, NULL); if (rg) DeleteObject(rg); }
        { HFONT big = MakeFont(S_font, ScaleI(32), 1), of = (HFONT)SelectObject(dc, big); q = band; q.left = 20; q.bottom = ScaleI(62); Txt(dc, L"DESKMON", &q, DT_SINGLELINE | DT_VCENTER, P.accTxt); SelectObject(dc, of); DeleteObject(big); }
        SelectObject(dc, g_fTb);
        q = band; q.left = 20; q.top = ScaleI(58); q.right = rc.right - ScaleI(110); Txt(dc, L"A DESKTOP INTERFACE FOR WINLATOR & WINE.", &q, DT_WORDBREAK, P.accTxt);
        y = band.bottom + 14; SetRect(&q, 20, y, rc.right - 20, y + ScaleI(26)); SelectObject(dc, g_fTbB); Txt(dc, L"Support me on GitHub.", &q, DT_SINGLELINE | DT_VCENTER, P.acc); SelectObject(dc, g_fTb);
        y += ScaleI(30); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(24)); Txt(dc, L"CREATOR - MADE AND DEVELOPED BY MONTY.", &q, DT_SINGLELINE | DT_VCENTER, P.panelTxt);
        y += ScaleI(28); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(44)); Txt(dc, URL_GH, &q, DT_WORDBREAK, P.panelDim);
        y += ScaleI(58); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(24)); SelectObject(dc, g_fTbB); Txt(dc, L"DEVELOPED APPLICATION:", &q, DT_SINGLELINE | DT_VCENTER, P.panelTxt); SelectObject(dc, g_fTb);
        y += ScaleI(26); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(22)); Txt(dc, L"FILES BY MONTY", &q, DT_SINGLELINE | DT_VCENTER, P.acc);
        y += ScaleI(24); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(24)); Txt(dc, L"A FILE MANAGER APPLICATION FOR WINE & WINLATOR.", &q, DT_WORDBREAK, P.panelTxt);
        y += ScaleI(30); SetRect(&q, 20, y, rc.right - 20, y + ScaleI(44)); Txt(dc, URL_GH2, &q, DT_WORDBREAK, P.panelDim);
        EndPaint(h, &ps); return 0; }
    case WM_COMMAND:
        if (LOWORD(w) == 1) ShellExecuteW(NULL, L"open", URL_GH, NULL, NULL, SW_SHOWNORMAL);
        else if (LOWORD(w) == 2) ShellExecuteW(NULL, L"open", URL_GH2, NULL, NULL, SW_SHOWNORMAL);
        else if (LOWORD(w) == 3) DestroyWindow(h);
        return 0;
    case WM_DESTROY: g_about = NULL; return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void AboutShow(void) {
    int sw = GetSystemMetrics(SM_CXSCREEN), W = ScaleI(480), H = ScaleI(520), bw;
    if (g_about) { SetForegroundWindow(g_about); return; }
    LoadAuthor();
    g_about = CreateWindowExW(WS_EX_TOPMOST, L"MontyAbout", L"About DeskMon", WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE, (sw - W) / 2, ScaleI(40), W, H, NULL, NULL, g_inst, NULL);
    if (!g_about) return;
    bw = W - 56;
    CreateWindowExW(0, L"BUTTON", L"Open GitHub - DeskMon (star the project)", WS_CHILD | WS_VISIBLE, 20, H - ScaleI(190), bw, ScaleI(48), g_about, (HMENU)(INT_PTR)1, g_inst, NULL);
    CreateWindowExW(0, L"BUTTON", L"Open GitHub - Files by Monty", WS_CHILD | WS_VISIBLE, 20, H - ScaleI(136), bw, ScaleI(44), g_about, (HMENU)(INT_PTR)2, g_inst, NULL);
    CreateWindowExW(0, L"BUTTON", L"Close", WS_CHILD | WS_VISIBLE, 20, H - ScaleI(86), bw, ScaleI(44), g_about, (HMENU)(INT_PTR)3, g_inst, NULL);
}
static void CheckAbout(void) {                           /* first run, then again after 15 days */
    long last = (long)MRd(L"app", L"lastAbout", 0), now = (long)time(NULL);
    if (last == 0 || now - last > 15L * 86400L) { AboutShow(); MWr(L"app", L"lastAbout", (int)now); }
}
