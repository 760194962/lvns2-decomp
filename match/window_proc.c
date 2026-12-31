extern int z0,z1,z2,z3,z4,z5,z6,z7,z8,z9,z10,z11,z12,z13,z14,z15,z16;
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

extern struct { short w, h; } g_sizes[8];



extern WORD g_view_h;
extern WORD g_frame_h;
void    pal_copy(Pal *dst, Pal *src);
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
extern WORD g_can_skip;
extern WORD g_view_w;
void    game_main(void), game_exit(char *msg);
extern WORD g_41BAEC;
extern DWORD     g_wnd_style;
extern Pal g_pal_target[16];
extern WNDENUMPROC g_win_proc;
extern BITMAPINFO *g_lock;
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern WORD g_click_y;
int     game_init(void);
extern WORD g_music_on;
extern WORD g_se_on;
extern WORD g_mouse_x;
extern BITMAPINFO *g_back_bmi;
extern WORD g_cd_wait;
extern char *g_about;
void    cd_stop(void), cd_play(BYTE n), se_stop(void), se_play(WORD loops, WORD param);
extern BITMAPINFO *g_front_bmi;
extern HWND      g_win_other;
extern WORD g_window_h;
HGLOBAL mem_alloc(DWORD size, char *tag);
extern WORD g_input_flags;
extern WORD g_mouse_y;
extern Pal g_pal_blank[16];
extern WORD g_mode;
extern BYTE *g_back_bits;
extern char *g_win_title;
BOOL CALLBACK    sound_dialog_proc(HWND h, UINT m, WPARAM w, LPARAM l);
extern WORD g_bpp;
extern BITMAPINFOHEADER g_back_head;
extern WORD g_screen_w;
extern BITMAPINFOHEADER g_front_head;
extern WORD *g_back_pal;
extern WORD *g_lock_pal;
extern WORD g_window_w;
extern WORD g_screen_h;
extern WORD g_win_found;
extern Pal g_pal_now[16];
extern BYTE *g_lock_bits;
extern HPALETTE  g_hpal;
extern char g_class_name[];
BOOL CALLBACK win_enum(HWND h, LPARAM l);
extern WORD g_click_x;
extern WORD g_rand_used;
extern WORD g_41BB10;
extern WORD g_size_id;
void    mem_init(void), mem_free_all(void), state_reset(void), input_poll(void), ini_write(void);
extern BITMAPINFO *g_back_dib;
extern HINSTANCE g_hinst;
extern WORD g_fade_steps;

// ?FUNCTION 0x407470
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    int k;
    HDC dc;
    short music;
    RECT rc;
    HLOCAL mem;
    int w;
    HMENU menu;
    short new_se;
    WORD track;
    POINTS *p;
    int i;
    short n;
    LOGPALETTE *lp;
    int h;
    short new_music;
    short se;


    g_hwnd = hwnd;
    switch (msg) {
    case WM_CREATE: {
        HDC dc;
        HLOCAL mem;
        LOGPALETTE *lp;
        HMENU menu;

        dc = GetDC(hwnd);
        g_bpp = GetDeviceCaps(dc, BITSPIXEL);
        g_fade_steps = g_bpp > 8 ? 15 : 47;
        mem = LocalAlloc(LMEM_MOVEABLE, 512);
        lp = LocalLock(mem);
        lp->palVersion = 0x300;
        lp->palNumEntries = 16;
        pal_copy((Pal *)lp->palPalEntry, g_pal_blank);
        pal_copy(g_pal_target, g_pal_blank);
        pal_copy(g_pal_now, g_pal_blank);
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
        LocalUnlock(mem);
        LocalFree(mem);
        g_front_head.biSize = sizeof(BITMAPINFOHEADER);
        g_front_head.biWidth = g_view_w;
        g_front_head.biHeight = g_view_h;
        g_front_head.biPlanes = 1;
        g_front_head.biBitCount = 8;
        g_front_head.biCompression = BI_RGB;
        g_front_head.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_front_head.biXPelsPerMeter = 0;
        g_front_head.biYPelsPerMeter = 0;
        g_front_head.biClrUsed = 0;
        g_front_head.biClrImportant = 0;
        g_front_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 0x428, "VmemDIB");
        g_lock = g_front_bmi = mem_lock(g_front_buffer);
        g_lock_pal = (WORD *)((BYTE *)g_front_bmi + 40);
        g_lock_bits = (BYTE *)g_front_bmi + 40 + 1024;
        g_front_bmi->bmiHeader = g_front_head;
        g_back_head.biSize = sizeof(BITMAPINFOHEADER);
        g_back_head.biWidth = g_view_w;
        g_back_head.biHeight = g_view_h;
        g_back_head.biPlanes = 1;
        g_back_head.biBitCount = 8;
        g_back_head.biCompression = BI_RGB;
        g_back_head.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_back_head.biXPelsPerMeter = 0;
        g_back_head.biYPelsPerMeter = 0;
        g_back_head.biClrUsed = 0;
        g_back_head.biClrImportant = 0;
        g_back_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 0x428, "VbufDIB");
        g_back_dib = g_back_bmi = mem_lock(g_back_buffer);
        g_back_pal = (WORD *)((BYTE *)g_back_bmi + 40);
        g_back_bits = (BYTE *)g_back_bmi + 40 + 1024;
        g_back_bmi->bmiHeader = g_back_head;
        for (i = 0; i < 16; i++)
            g_lock_pal[i] = i;
        for (; i < 256; i++)
            g_lock_pal[i] = 0;
        for (i = 0; i < 640 * 400; i++)
            g_lock_bits[i] = 0;
        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);
        menu = GetMenu(g_hwnd);
        for (i = 0; i < 8; i++) {
            if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40000 + i, MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        g_size_id = 40002;
        ReleaseDC(g_hwnd, dc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        break;
    }
    case WM_SIZE:
        g_window_w = LOWORD(lParam);
        g_window_h = HIWORD(lParam);
        if (g_sizes[g_size_id - 40000].w != g_window_w || g_sizes[g_size_id - 40000].h != g_window_h)
            g_size_id = 40008;
        InvalidateRect(hwnd, NULL, FALSE);
        break;
    case WM_PAINT:
        BeginPaint(hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);
        g_lock = mem_lock(g_front_buffer);
        g_lock_bits = (BYTE *)g_lock + 40 + 1024;
        if (g_size_id != 40002)
            StretchDIBits(ps.hdc, 0, 0, g_window_w, g_window_h, 0, 0, g_view_w, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS, SRCCOPY);
        else
            SetDIBitsToDevice(ps.hdc, 0, 0, g_view_w, g_view_h, 0, 0, 0, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS);
        mem_unlock(g_front_buffer);
        EndPaint(g_hwnd, &ps);
        break;
    case WM_DISPLAYCHANGE: {
                extern int w1_0,w1_1,w1_2,w1_3,w1_4,w1_5;

        g_frame_h = n = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
        g_screen_h = GetSystemMetrics(SM_CYSCREEN);
        g_screen_w = GetSystemMetrics(SM_CXSCREEN);
        menu = GetMenu(g_hwnd);
        for (i = 0; i < 8; i++) {
            if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40000 + i, MF_GRAYED | MF_DISABLED);
            else
                EnableMenuItem(menu, 40000 + i, MF_ENABLED);
        }
        SendMessage(hwnd, WM_COMMAND, 40002, 0);
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000:
        case 40001:
        case 40002:
        case 40003:
        case 40004:
        case 40005:
        case 40006:
        case 40007: {
                extern int w2_0,w2_1,w2_2,w2_3,w2_4,w2_5;

            if (g_size_id == LOWORD(wParam))
                break;
            w = g_sizes[LOWORD(wParam) - 40000].w;
            h = g_sizes[LOWORD(wParam) - 40000].h;
            if (g_screen_w >= w && g_screen_h >= h) {
                g_size_id = LOWORD(wParam);
                rect_set(&rc, 0, 0, w, h);
                AdjustWindowRect(&rc, g_wnd_style, TRUE);
                w = rc.right - rc.left;
                h = rc.bottom - rc.top;
                g_window_w = g_view_w;
                g_window_h = g_view_h;
                MoveWindow(g_hwnd, (g_screen_w - w) / 2, (g_screen_h - h) / 2, w, h, TRUE);
                InvalidateRect(g_hwnd, NULL, FALSE);
            } else {
                MessageBox(hwnd, "\202\261\202\314\203T\203C\203Y\202\311\202\315\225\317\215X\202\305\202\253\202\334\202\271\202\361", "\203T\203C\203Y\225\317\215X", MB_ICONHAND);
            }
            break;
        }
        case 40020:
            music = g_music_on;
            se = g_se_on;
            DialogBox(g_hinst, "MAX_DIALOG", hwnd, sound_dialog_proc);
            new_music = g_music_on;
            new_se = g_se_on;
            ini_write();
            if (g_music_on != music) {
                track = g_state.cd_no;
                g_music_on = music;
                cd_stop();
                g_music_on = new_music;
                cd_play(track);
            }
            if (se != g_se_on) {
                g_se_on = se;
                se_stop();
                g_se_on = new_se;
                if (g_state.se_loops != 1)
                    se_play(g_state.se_loops, g_state.se_param);
            }
            break;
        case 40030:
            if (g_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;
        case 40040:
            MessageBox(hwnd, g_about, "Leaf Visual Novel Series Vol.1 \201u\216\264\201v", MB_ICONASTERISK);
            break;
        case 40050:
            if (MessageBox(hwnd, "\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", "\217I\227\271\202\265\202\334\202\267", MB_ICONQUESTION | MB_OKCANCEL) == IDOK)
                game_exit(0);
            break;
        }
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE) {
            if (MessageBox(hwnd, "\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", "\217I\227\271\202\265\202\334\202\267", MB_ICONQUESTION | MB_OKCANCEL) == IDOK)
                game_exit(0);
        } else {
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;
    case WM_TIMER:
        g_41BB10++;
        if (g_cd_wait > 0)
            g_cd_wait--;
        if (g_rand_used > 0)
            g_rand_used--;
        if (g_41BAEC > 0)
            g_41BAEC--;
        break;
    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        break;
    case WM_LBUTTONDOWN:
        g_input_flags |= 0x20;
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        break;
    case WM_RBUTTONDOWN:
        g_input_flags |= 0x10;
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        break;
    case WM_QUERYNEWPALETTE:
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, dc);
        break;
    case WM_PALETTECHANGED:
        if (LOWORD(hwnd) != LOWORD(wParam)) {
            dc = GetDC(hwnd);
            SelectPalette(dc, g_hpal, FALSE);
            if (RealizePalette(dc))
                UpdateColors(dc);
            ReleaseDC(g_hwnd, dc);
        }
        break;
    case MM_WOM_DONE:
        se_stop();
        break;
    case WM_USER:
        if (game_init() == 1)
            game_main();
    case WM_DESTROY:
        game_exit(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
