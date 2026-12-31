/* The window procedure. The game itself runs in a thread of its own.
 * The first unused declarations have to stand before windows.h: they number the Windows functions. */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14,zp15,zp16,zp17,zp18,zp19,zp20,zp21,zp22,zp23,zp24,zp25,zp26;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23,zq24,zq25,zq26,zq27,zq28;
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x40E880 game_thread
// SYMBOL 0x4187A8 g_pal_def_a
// SYMBOL 0x41A548 g_size_id
// SYMBOL 0x41DA30 g_window_w
// SYMBOL 0x4191D8 g_sizes
// SYMBOL 0x41D8A0 g_front_head
// SYMBOL 0x41D980 g_back_head
// SYMBOL 0x41DA54 g_front_bmi
// SYMBOL 0x41A544 g_back_bmi
// SYMBOL 0x41D874 g_back_dib
// SYMBOL 0x41D760 g_back_pal
// SYMBOL 0x41A550 g_back_bits
// SYMBOL 0x41DA44 g_screen_w
// SYMBOL 0x41DA46 g_screen_h
// SYMBOL 0x41DA50 g_frame_h
// SYMBOL 0x41D738 g_wnd_style
// SYMBOL 0x41A4E4 g_hinst
// SYMBOL 0x41A4F4 g_thread
// SYMBOL 0x41D758 g_thread_code
// SYMBOL 0x41DA2C g_thread_id
// SYMBOL 0x41D6E4 g_was_iconic
// SYMBOL 0x41A570 g_menu_drawn
// SYMBOL 0x41D8CA g_old_size_id
// SYMBOL 0x41C65E g_click_x
// SYMBOL 0x41C660 g_click_y
// SYMBOL 0x418788 g_about
// SYMBOL 0x418790 g_win_title
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// SYMBOL 0x41DA28 g_can_skip
// SYMBOL 0x41A54A g_rand_used
// SYMBOL 0x41D764 g_41D764
// SYMBOL 0x41D73C g_41D73C
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D960 g_se_sem

typedef struct { BYTE r, g, b, f; } Pal;

extern struct { short w, h; } g_sizes[8];

#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }
/* No code, but one more temporary. The compiler settles equal choices between registers and orders by the numbers of its
 * temporaries and symbols (mod 32), so these and the unused declarations at the top put the numbers where the original
 * had them. What stood there in the original is not known. */
#define T   switch (0) { case 0: ; }
#define T10 T T T T T T T T T T
#define QUIT { GetExitCodeThread(g_thread, &g_thread_code); TerminateThread(g_thread, g_thread_code); game_exit(0); }

extern WORD   g_bpp, g_fade_steps, g_view_w, g_view_h;
extern WORD   g_size_id;
extern volatile WORD g_window_w, g_window_h;
extern WORD   g_screen_w, g_screen_h, g_frame_h;
extern WORD   g_old_size_id, g_menu_drawn;
extern int    g_was_iconic;
extern WORD   g_music_on, g_se_on, g_cd_wait, g_rand_used, g_41D764, g_41D73C;
extern WORD   g_mode, g_can_skip, g_cd_thread;
extern WORD   g_mouse_x, g_mouse_y, g_click_x, g_click_y, g_input_flags;
extern DWORD  g_wnd_style;
extern char  *g_about, *g_win_title;
extern Pal    g_pal_def_a[16], g_pal_target[16], g_pal_now[32];
extern HPALETTE  g_hpal;
extern HINSTANCE g_hinst;
extern HANDLE g_cd_sem, g_se_sem, g_thread;
extern DWORD  g_thread_code, g_thread_id;
extern BITMAPINFOHEADER g_front_head, g_back_head;
extern BITMAPINFO *g_lock, *g_front_bmi, *g_back_bmi, *g_back_dib;
extern WORD  *g_lock_pal, *g_back_pal;
extern BYTE  *g_lock_bits, *g_back_bits;
void    pal_copy(Pal *dst, Pal *src);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
HGLOBAL mem_alloc(DWORD size, char *tag);
void    ini_write(void);
int     game_init(void);
void    game_main(void), game_exit(char *msg);
void    cd_stop(void), cd_play(BYTE n), se_stop(void), se_play(WORD loops, WORD param);
DWORD   game_thread(void);
BOOL CALLBACK sound_dialog_proc(HWND h, UINT m, WPARAM w, LPARAM l);
extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13;

// FUNCTION 0x40EC70
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int win_w;
    int i;
    PAINTSTRUCT ps;
    DEVMODE dm;
    HDC dc;
    int win_h;
    RECT rc;
    int w;
    int h;
    HMENU menu;

    g_hwnd = hwnd;
    switch (msg) {
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);

    case WM_CREATE: {
        HLOCAL hlp;
        LOGPALETTE *lp;

        dc = GetDC(hwnd);
        g_bpp = GetDeviceCaps(dc, BITSPIXEL);
        g_fade_steps = g_bpp > 8 ? 15 : 47;
        hlp = LocalAlloc(LMEM_MOVEABLE, 544);
        lp = (LOGPALETTE *)LocalLock(hlp);
        lp->palVersion = 0x300;
        lp->palNumEntries = 32;
        pal_copy((Pal *)lp->palPalEntry, g_pal_def_a);
        for (i = 16; i < 32; i++) {
            lp->palPalEntry[i].peRed = 0;
            lp->palPalEntry[i].peGreen = 0;
            lp->palPalEntry[i].peBlue = 0;
            lp->palPalEntry[i].peFlags = 1;
        }
        T
        pal_copy(g_pal_target, g_pal_def_a);
        pal_copy(g_pal_now, g_pal_def_a);
        for (i = 16; i < 32; i++) {
            g_pal_now[i].r = 0;
            g_pal_now[i].g = 0;
            g_pal_now[i].b = 0;
            g_pal_now[i].f = 1;
        }
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        LocalUnlock(hlp);
        LocalFree(hlp);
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
        g_front_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 1064, "VmemDIB");
        g_lock = g_front_bmi = (BITMAPINFO *)mem_lock(g_front_buffer);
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
        g_back_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 1064, "VbufDIB");
        g_back_dib = g_back_bmi = (BITMAPINFO *)mem_lock(g_back_buffer);
        g_back_pal = (WORD *)((BYTE *)g_back_dib + 40);
        g_back_bits = (BYTE *)g_back_bmi + 40 + 1024;
        g_back_bmi->bmiHeader = g_back_head;
        for (i = 0; i < 32; i++)
            g_lock_pal[i] = i;
        for (; i < 256; i++)
            g_lock_pal[i] = 0;
        for (i = 0; i < 640 * 400; i++)
            g_lock_bits[i] = 0;
        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);
        menu = GetMenu(g_hwnd);
        for (i = 0;; i++) {
            if (!EnumDisplaySettings(NULL, i, &dm)) {
                EnableMenuItem(menu, 40000, MF_GRAYED | MF_DISABLED);
                break;
            }
            if (dm.dmPelsWidth == 640 && dm.dmPelsHeight == 480) {
                EnableMenuItem(menu, 40000, MF_ENABLED);
                break;
            }
        }
        for (i = 0; i < 8; i++) {
            if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        g_size_id = 40003;
        g_was_iconic = 0;
        ReleaseDC(g_hwnd, dc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        break;
    }

    case WM_DESTROY:
        QUIT;
        break;

    case WM_SIZE:
        T10 T10 T10
        if (g_size_id != 40000) {
            g_window_w = LOWORD(lParam);
            g_window_h = HIWORD(lParam);
            g_size_id = 40009;
            for (i = 0; i < 8; i++) {
                if (g_window_w == g_sizes[i].w && g_window_h == g_sizes[i].h)
                    g_size_id = 40001 + i;
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        break;

    case WM_ACTIVATE:
        if (g_was_iconic == 1) {
            g_was_iconic = 0;
            PostMessage(hwnd, WM_DISPLAYCHANGE, 0, 0);
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_PAINT:
        T10 T10 T10
        BeginPaint(hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);
        g_lock = (BITMAPINFO *)mem_lock(g_front_buffer);
        g_lock_bits = (BYTE *)g_lock + 40 + 1024;
        if (g_size_id == 40000) {
            SetDIBitsToDevice(ps.hdc, 0, 0, 640, 400, 0, 0, 0, 400, g_lock_bits, g_lock, DIB_PAL_COLORS);
            mem_unlock(g_front_buffer);
            PatBlt(ps.hdc, 0, 400, 640, 80, BLACKNESS);
            EndPaint(g_hwnd, &ps);
        } else {
            if (g_size_id == 40003)
                SetDIBitsToDevice(ps.hdc, 0, 0, g_view_w, g_view_h, 0, 0, 0, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS);
            else
                StretchDIBits(ps.hdc, 0, 0, g_window_w, g_window_h, 0, 0, g_view_w, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS, SRCCOPY);
            mem_unlock(g_front_buffer);
            EndPaint(g_hwnd, &ps);
        }
        break;

    case WM_ACTIVATEAPP:
        if (g_size_id == 40000 && !wParam)
            SendMessage(hwnd, WM_COMMAND, 40003, 0);
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_DISPLAYCHANGE:
        if (IsIconic(hwnd) != 1) {
            g_frame_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
            g_screen_h = GetSystemMetrics(SM_CYSCREEN);
            g_screen_w = GetSystemMetrics(SM_CXSCREEN);
            if (g_size_id != 40000) {
                menu = GetMenu(g_hwnd);
                for (i = 0; i < 8; i++) {
                    if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                        EnableMenuItem(menu, 40001 + i, MF_GRAYED | MF_DISABLED);
                    else
                        EnableMenuItem(menu, 40001 + i, MF_ENABLED);
                }
                if (g_old_size_id == 40009)
                    SendMessage(hwnd, WM_COMMAND, 40003, 0);
            }
        } else {
            g_was_iconic = 1;
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_NCHITTEST: {
        int r;

        r = DefWindowProc(hwnd, msg, wParam, lParam);
        if (g_size_id == 40000) {
            if (r == HTMENU) {
                if (g_menu_drawn == 0) {
                    g_menu_drawn = 1;
                    DrawMenuBar(g_hwnd);
                    return r;
                }
            } else if (r == HTCLIENT) {
                g_menu_drawn = 0;
                DrawMenuBar(g_hwnd);
            }
        }
        return r;
    }

    case WM_NCPAINT:
        T T T
        if (g_size_id == 40000 && g_menu_drawn == 0) {
            dc = GetWindowDC(hwnd);
            PatBlt(dc, 0, 0, GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640,
                   GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU) + GetSystemMetrics(SM_CYFIXEDFRAME), BLACKNESS);
            ReleaseDC(g_hwnd, dc);
        } else {
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000:
            if (g_size_id == 40000)
                break;
            dm.dmSize = sizeof(DEVMODE);
            dm.dmDriverExtra = 0;
            dm.dmPelsWidth = 640;
            dm.dmPelsHeight = 480;
            dm.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
            g_old_size_id = g_size_id;
            g_size_id = 40000;
            if (ChangeDisplaySettings(&dm, 0) == DISP_CHANGE_SUCCESSFUL) {
                if (IsZoomed(g_hwnd) == 1)
                    ShowWindow(g_hwnd, SW_SHOWNORMAL);
                SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                w = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
                h = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480 + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
                rect_set(&rc, 0, 0, w, h);
                g_window_w = 640;
                g_window_h = 400;
                MoveWindow(g_hwnd, -GetSystemMetrics(SM_CXFIXEDFRAME),
                           -(GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFIXEDFRAME)), w, h, TRUE);
                InvalidateRect(g_hwnd, NULL, FALSE);
                g_menu_drawn = 0;
            } else {
                g_size_id = g_old_size_id;
            }
            g_old_size_id = 40009;
            break;
        case 40001:
        case 40002:
        case 40003:
        case 40004:
        case 40005:
        case 40006:
        case 40007:
        case 40008:
            if (g_size_id == LOWORD(wParam))
                break;
            if (g_size_id == 40000) {
                g_old_size_id = LOWORD(wParam);
                g_size_id = 40009;
                SetWindowPos(g_hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
                ChangeDisplaySettings(NULL, 0);
                g_size_id = 40003;
                g_old_size_id = 40009;
            }
            w = win_w = g_sizes[LOWORD(wParam) - 40001].w;
            h = win_h = g_sizes[LOWORD(wParam) - 40001].h;
            if (g_screen_w >= win_w && g_screen_h >= win_h) {
                g_window_w = 0;
                g_window_h = 0;
                g_size_id = wParam;
                rect_set(&rc, 0, 0, w, h);
                AdjustWindowRect(&rc, g_wnd_style, TRUE);
                win_w = rc.right - rc.left;
                win_h = rc.bottom - rc.top;
                MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                while (g_window_w == 0 && g_window_h == 0)
                    ;
                if (g_window_w != w || g_window_h != h) {
                    g_size_id = (WORD)wParam;
                    win_w = w + win_w - g_window_w;
                    win_h = h + win_h - g_window_h;
                    MoveWindow(g_hwnd, (g_screen_w - win_w) / 2, (g_screen_h - win_h) / 2, win_w, win_h, TRUE);
                }
                InvalidateRect(g_hwnd, NULL, FALSE);
            } else {
                MessageBox(g_hwnd, "\202\261\202\314\203T\203C\203Y\202\311\202\315\225\317\215X\202\305\202\253\202\334\202\271\202\361", g_win_title, MB_ICONHAND);
            }
            break;
        case 40020: {
            short old_music, old_se, now_music, now_se;
            WORD track;

        T
            if (g_cd_thread)
                break;
            g_cd_thread++;
            WaitForSingleObject(g_cd_sem, INFINITE);
            old_music = g_music_on;
            old_se = g_se_on;
            DialogBox(g_hinst, "MAX_DIALOG", g_hwnd, sound_dialog_proc);
            now_music = g_music_on;
            now_se = g_se_on;
            ini_write();
            if (g_music_on != old_music) {
                track = g_state.cd_no;
                g_music_on = old_music;
                cd_stop();
                g_music_on = now_music;
                cd_play((BYTE)track);
            }
            if (g_se_on != old_se) {
                g_se_on = old_se;
                SE(se_stop());
                g_se_on = now_se;
                if (g_state.se_loops != 1)
                    SE(se_play(g_state.se_loops, g_state.se_param));
            }
            ReleaseSemaphore(g_cd_sem, 1, NULL);
            g_cd_thread--;
            break;
        }
        case 40030:
            if (g_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;
        case 40040:
            MessageBox(hwnd, g_about, g_win_title, MB_ICONINFORMATION);
            break;
        case 40050:
            if (MessageBox(hwnd, "\217I\227\271\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", g_win_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                QUIT;
                }
            break;
        }
        break;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE) {
            if (MessageBox(hwnd, "\217I\227\271\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", g_win_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                QUIT;
                }
            break;
        }
        return DefWindowProc(hwnd, msg, wParam, lParam);

    case WM_TIMER:
        g_41D764++;
        if (g_cd_wait > 0)
            g_cd_wait--;
        if (g_rand_used > 0)
            g_rand_used--;
        if (g_41D73C > 0)
            g_41D73C--;
        break;

    case WM_MENUSELECT:
        if (g_size_id == 40000 && g_menu_drawn == 0) {
            g_menu_drawn = 1;
            DrawMenuBar(hwnd);
        }
        return DefWindowProc(g_hwnd, msg, wParam, lParam);

    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        break;

    case WM_LBUTTONDOWN:
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        g_input_flags |= 0x20;
        break;

    case WM_RBUTTONDOWN:
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        g_input_flags |= 0x10;
        break;

    case WM_QUERYNEWPALETTE:
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, dc);
        break;

    case WM_PALETTECHANGED:
        if ((WORD)hwnd == (WORD)wParam)
            break;
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            UpdateColors(dc);
        ReleaseDC(g_hwnd, dc);
        break;

    case MM_WOM_DONE:
        if (g_state.se_playing == 1)
            SE(se_stop());
        break;

    case WM_USER:
        g_cd_sem = CreateSemaphore(NULL, 1, 1, "sMus");
        g_se_sem = CreateSemaphore(NULL, 1, 1, "sPcm");
        if (game_init() == 1)
            g_thread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)game_thread, 0, 0, &g_thread_id);
        else
            game_exit(NULL);
        break;
    }
    return 0;
}
