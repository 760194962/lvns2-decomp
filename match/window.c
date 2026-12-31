/* The program's entry: one instance only, the window, the 256-colour question, the message loop */
#include "match.h"
// SYMBOL 0x419380 g_msg_running
// SYMBOL 0x41930C g_ask_256
// SYMBOL 0x4192C0 g_ask_reboot
// SYMBOL 0x418798 g_class_name
// SYMBOL 0x41878C g_window_title
// SYMBOL 0x41D756 g_win_found
// SYMBOL 0x41A4E8 g_win_other
// SYMBOL 0x40E890 win_enum
// SYMBOL 0x41A4F0 g_win_proc
// SYMBOL 0x41D9D0 g_win_name
// SYMBOL 0x4191D0 g_win_count
// SYMBOL 0x4191CC g_win_same

// SYMBOL 0x418790 g_win_title
// SYMBOL 0x40CF30 state_reset
// SYMBOL 0x40EC70 window_proc
// SYMBOL 0x4063B0 mem_init
// SYMBOL 0x406670 mem_free_all
// SYMBOL 0x40D460 rect_set
// SYMBOL 0x41D738 g_wnd_style
// SYMBOL 0x40D340 input_poll
// SYMBOL 0x41DA50 g_frame_h
// SYMBOL 0x41DA44 g_screen_w
// SYMBOL 0x41DA46 g_screen_h
// SYMBOL 0x41A4E4 g_hinst
// SYMBOL 0x41D734 g_hwnd



extern HINSTANCE g_hinst;
extern char   g_class_name[], *g_window_title, *g_win_title;
extern DWORD  g_wnd_style;
void state_reset(void);
void rect_set(RECT *r, int x, int y, int w, int h);
BOOL CALLBACK win_enum(HWND w, LPARAM lp);
extern char g_msg_running[];
LRESULT CALLBACK window_proc(HWND w, UINT m, WPARAM wp, LPARAM lp);
extern HWND   g_win_other;
extern WORD g_win_count, g_win_same;
void input_poll(void);
extern WORD   g_win_found, g_frame_h, g_screen_w, g_screen_h;
extern char g_win_name[];
extern WNDENUMPROC g_win_proc;
extern char   g_ask_256[], g_ask_reboot[];
short sjis_strlen(char *s);
void mem_init(void), mem_free_all(void);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28;
// FUNCTION 0x40E930
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    extern int q_5,q_4,q_3,q_2,q_1;
    WNDCLASSEX wc;
    extern int q_7,q_6;
    int cy;
    MSG msg;
    extern int q_8;
    RECT rc;
    extern int q_13,q_12,q_11,q_10,q_9;
    DEVMODE dm;
    int r;
    extern int q_14;
    HDC dc;
    extern int q_19,q_18,q_17,q_16,q_15;
    HWND w;
    int cx;


    g_win_proc = win_enum;
    g_win_found = 0;
    EnumWindows(win_enum, 0);
    if (g_win_found == 1) {
        MessageBox(g_hwnd, g_msg_running, g_win_title, MB_ICONHAND);
        if (IsIconic(g_win_other))
            ShowWindow(g_win_other, SW_RESTORE);
        SetForegroundWindow(g_win_other);
        return 0;
    }
    if (prev)
        return 0;
    mem_init();
    state_reset();
    wc.style = 0;
    wc.lpfnWndProc = window_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 4;
    wc.hInstance = inst;
    wc.hIcon = LoadIcon(inst, "MAX_ICON");
    wc.hIconSm = LoadIcon(inst, "MAX_ICON");
    wc.hCursor = LoadCursor(inst, "MAX_CURSOR");
    wc.hbrBackground = GetStockObject(NULL_BRUSH);
    wc.lpszClassName = g_class_name;
    wc.lpszMenuName = "MAX_MENU";
    wc.cbSize = sizeof(wc);
    if (!RegisterClassEx(&wc))
        return 0;
    g_frame_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
    g_screen_w = GetSystemMetrics(SM_CXSCREEN);
    g_wnd_style = WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
    rect_set(&rc, 0, 0, 640, 400);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    cx = rc.right - rc.left;
    cy = rc.bottom - rc.top;
    w = CreateWindow(g_class_name, g_window_title, g_wnd_style, (g_screen_w - cx) / 2,
                     (g_screen_h - cy) / 2, cx, cy, NULL, NULL, inst, NULL);
    g_hinst = inst;
    dc = GetDC(w);
    if (GetDeviceCaps(dc, BITSPIXEL) > 8) {
        dm.dmBitsPerPel = 8;
        dm.dmFields = DM_BITSPERPEL;
        dm.dmSize = sizeof(dm);
        dm.dmDriverExtra = 0;
        r = ChangeDisplaySettings(&dm, CDS_TEST);
        if (r == DISP_CHANGE_SUCCESSFUL || r == DISP_CHANGE_RESTART) {
            if (MessageBox(g_hwnd, g_ask_256, g_win_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (r == DISP_CHANGE_RESTART) {
                    if (MessageBox(g_hwnd, g_ask_reboot, g_win_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                        r = 0;
                }
                if (r == 0) {
                    if (ChangeDisplaySettings(&dm, CDS_UPDATEREGISTRY) == DISP_CHANGE_RESTART)
                        ExitWindowsEx(EWX_REBOOT, 0);
                }
            }
        }
    }
    ReleaseDC(w, dc);
    ShowWindow(w, show);
    UpdateWindow(w);
    SendMessage(w, WM_USER, 0, 0);
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        input_poll();
    }
    mem_free_all();
    return msg.wParam;
}
