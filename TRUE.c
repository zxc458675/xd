#include <windows.h>
#include <shellapi.h>
#include <wchar.h>
#define URL L"https://drive.google.com/file/d/19O0-JEIS9Z9nR7KdAREjyp9obvmt-mQQ/view?usp=sharing"
static HWND edit, msg, lnk;
static HFONT font, ufont;
LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_COMMAND) {
        if (LOWORD(w) == IDOK) {
            wchar_t k[64]; GetWindowTextW(edit, k, 64);
            BOOL ok = !wcscmp(k, L"latin3317132jd");
            SetWindowTextW(msg, ok ? L"Ключ принят" : L"Неверный ключ");
            ShowWindow(lnk, ok ? SW_SHOW : SW_HIDE);
        } else if (LOWORD(w) == 100 && HIWORD(w) == STN_CLICKED)
            ShellExecuteW(h, L"open", URL, NULL, NULL, SW_SHOWNORMAL);
        return 0;
    }
    if (m == WM_CTLCOLORSTATIC) {
        SetTextColor((HDC)w, (HWND)l == lnk ? RGB(90,160,255) : RGB(232,232,232));
        SetBkColor((HDC)w, 0);
        return (LRESULT)GetStockObject(BLACK_BRUSH);
    }
    if (m == WM_SETCURSOR && (HWND)w == lnk) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, w, l);
}
static HWND add(HWND p, const wchar_t *cls, const wchar_t *t, DWORD s, int y, int ht, int id) {
    HWND c = CreateWindowW(cls, t, WS_CHILD|WS_VISIBLE|s, 40, y, 320, ht, p, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)font, TRUE);
    return c;
}
int WINAPI wWinMain(HINSTANCE i, HINSTANCE p, PWSTR cmd, int show) {
    font = CreateFontW(20,0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    ufont = CreateFontW(20,0,0,0,400,0,1,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = proc; wc.hInstance = i; wc.lpszClassName = L"T";
    wc.hbrBackground = GetStockObject(BLACK_BRUSH); wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);
    RECT r = {0,0,400,240};
    DWORD st = WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    AdjustWindowRect(&r, st, FALSE);
    HWND h = CreateWindowW(L"T", L"TRUE", st, CW_USEDEFAULT, CW_USEDEFAULT, r.right-r.left, r.bottom-r.top, NULL, NULL, i, NULL);
    add(h, L"STATIC", L"Введите ключ", SS_CENTER, 25, 28, 0);
    edit = add(h, L"EDIT", L"", WS_BORDER|WS_TABSTOP|ES_CENTER|ES_AUTOHSCROLL, 62, 30, 101);
    add(h, L"BUTTON", L"OK", WS_TABSTOP|BS_DEFPUSHBUTTON, 105, 34, IDOK);
    msg = add(h, L"STATIC", L"", SS_CENTER, 155, 28, 0);
    lnk = add(h, L"STATIC", L"Открыть ссылку", SS_CENTER|SS_NOTIFY, 190, 28, 100);
    SendMessageW(lnk, WM_SETFONT, (WPARAM)ufont, TRUE);
    ShowWindow(lnk, SW_HIDE);
    ShowWindow(h, show); SetFocus(edit);
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0))
        if (!IsDialogMessageW(h, &m)) { TranslateMessage(&m); DispatchMessageW(&m); }
    return 0;
}
