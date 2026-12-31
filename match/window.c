/* WinMain and the window procedure */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// ?SYMBOL 0x4188D0 g_win_proc
// ?SYMBOL 0x413B60 g_pal_blank
// ?SYMBOL 0x413DF4 g_win_title
// ?SYMBOL 0x4188C8 g_win_other
// SYMBOL 0x41A54A g_rand_used
// ?SYMBOL 0x41BAEC g_41BAEC
// ?SYMBOL 0x41BB06 g_win_found
// ?SYMBOL 0x41BB10 g_41BB10
// SYMBOL 0x41DA28 g_can_skip
// ?SYMBOL 0x4188C4 g_hinst
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// ?SYMBOL 0x41AA34 g_click_x
// ?SYMBOL 0x41AA36 g_click_y
// ?SYMBOL 0x413B50 g_class_name
// ?SYMBOL 0x413DF0 g_about
// ?SYMBOL 0x413E00 g_sizes
// ?SYMBOL 0x418948 g_size_id
// ?SYMBOL 0x41BAE8 g_wnd_style
// ?SYMBOL 0x41BDC8 g_frame_h
// ?SYMBOL 0x41BDBE g_screen_h
// ?SYMBOL 0x41BDBC g_screen_w
// ?SYMBOL 0x41BD10 g_front_head
// ?SYMBOL 0x41BD60 g_back_head
// ?SYMBOL 0x41BDCC g_front_bmi
// ?SYMBOL 0x418944 g_back_bmi
// ?SYMBOL 0x41BCE4 g_back_dib
// ?SYMBOL 0x41BB0C g_back_pal
// ?SYMBOL 0x418950 g_back_bits

typedef struct { BYTE r, g, b, f; } Pal;

extern WNDENUMPROC g_win_proc;
extern WORD      g_win_found, g_size_id, g_frame_h, g_screen_h, g_screen_w;
extern WORD      g_bpp, g_fade_steps, g_window_w, g_window_h, g_view_w, g_view_h;
extern WORD      g_music_on, g_se_on, g_mode, g_can_skip, g_input_flags, g_mouse_x, g_mouse_y, g_click_x, g_click_y;
extern WORD      g_41BB10, g_cd_wait, g_rand_used, g_41BAEC;
extern HWND      g_win_other;
extern HINSTANCE g_hinst;
extern DWORD     g_wnd_style;
extern char     *g_win_title, *g_about, g_class_name[];
extern HPALETTE  g_hpal;
extern Pal       g_pal_blank[16], g_pal_target[16], g_pal_now[16];
extern BITMAPINFOHEADER g_front_head, g_back_head;
extern BITMAPINFO *g_front_bmi, *g_back_bmi, *g_lock, *g_back_dib;
extern WORD     *g_lock_pal, *g_back_pal;
extern BYTE     *g_lock_bits, *g_back_bits;
extern struct { short w, h; } g_sizes[8];

BOOL CALLBACK win_enum(HWND h, LPARAM l);
void    mem_init(void), mem_free_all(void), state_reset(void), input_poll(void), ini_write(void);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    pal_copy(Pal *dst, Pal *src);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     game_init(void);
void    game_main(void), game_exit(char *msg);
void    cd_stop(void), cd_play(BYTE n), se_stop(void), se_play(WORD loops, WORD param);
BOOL CALLBACK    sound_dialog_proc(HWND h, UINT m, WPARAM w, LPARAM l);
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// FUNCTION 0x40E930
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    RECT     rc;
    WNDCLASS wc;
    MSG      msg;
    HWND     w;
    int      cx, cy;

    g_win_proc = win_enum;
    g_win_found = 0;
    EnumWindows(win_enum, 0);
    if (g_win_found == 1) {
        MessageBox(g_hwnd, "\212\371\202\311\216\300\215s\202\263\202\352\202\304\202\242\202\334\202\267", "\201u\216\264\201v\201|\202\265\202\270\202\255\201|", MB_ICONHAND);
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
    wc.cbWndExtra = 0;
    wc.hInstance = inst;
    wc.hIcon = LoadIcon(inst, "MAX_ICON");
    wc.hCursor = LoadCursor(inst, "MAX_CURSOR");
    wc.hbrBackground = GetStockObject(NULL_BRUSH);
    wc.lpszClassName = g_class_name;
    wc.lpszMenuName = "MAX_MENU";
    if (!RegisterClass(&wc))
        return 0;
    g_frame_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
    g_screen_w = GetSystemMetrics(SM_CXSCREEN);
    g_wnd_style = WS_OVERLAPPEDWINDOW;
    rect_set(&rc, 0, 0, 640, 400);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    cx = rc.right - rc.left;
    cy = rc.bottom - rc.top;
    w = CreateWindow(g_class_name, g_win_title, g_wnd_style, (g_screen_w - cx) / 2, (g_screen_h - cy) / 2, cx, cy, NULL, NULL, inst, NULL);
    g_hinst = inst;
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

