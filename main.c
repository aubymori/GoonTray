#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)

HMENU hmenu = NULL;

LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam)
{
    NOTIFYICONDATAA nid;
    POINT pt;

    if (uMsg == WM_CREATE)
    {
        nid.cbSize = sizeof(NOTIFYICONDATAA);
        nid.hWnd = hwnd;
        nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        nid.uCallbackMessage = 1025;
        nid.hIcon = LoadIconA(HINST_THISCOMPONENT, MAKEINTRESOURCEA(1));
        lstrcpyA(nid.szTip, "GoonTray");
        Shell_NotifyIconA(NIM_ADD, &nid);
        return 0;
    }
    else if (uMsg == 1025 && LOWORD(lParam) == WM_RBUTTONDOWN)
    {
        if (!hmenu)
        {
            hmenu = CreatePopupMenu();
            AppendMenuA(hmenu, MF_STRING, 1, "E&xit");
        }

        GetCursorPos(&pt);
        if (1 == TrackPopupMenu(hmenu, TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, 0, hwnd, NULL))
        {
            nid.cbSize = sizeof(NOTIFYICONDATAA);
            nid.hWnd = hwnd;
            nid.uFlags = 0;
            Shell_NotifyIconA(NIM_DELETE, &nid);
            PostQuitMessage(0);
        }
        return 0;
    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}

void main(void)
{
    WNDCLASSA wc;
    MSG msg;

    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = HINST_THISCOMPONENT;
    wc.hIcon         = NULL;
    wc.hCursor       = NULL;
    wc.hbrBackground = NULL;
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = "GoonTray";
    RegisterClassA(&wc);

    CreateWindowExA(
        0, "GoonTray", NULL, 0,
        0, 0, 0, 0, NULL, NULL, HINST_THISCOMPONENT,
        NULL);

    while (GetMessageA(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    ExitProcess(0);
}