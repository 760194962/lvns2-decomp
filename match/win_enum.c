/* Looks for a window of the game that is already open */
#include "match.h"
// SYMBOL 0x419380 g_msg_running
// SYMBOL 0x41930C g_ask_256
// SYMBOL 0x4192C0 g_ask_reboot
// SYMBOL 0x418798 g_class_name
// SYMBOL 0x41878C g_window_title
// SYMBOL 0x41D756 g_win_found
// SYMBOL 0x41A4E8 g_win_other
// SYMBOL 0x41A4F0 g_win_proc
// SYMBOL 0x41D9D0 g_win_name
// SYMBOL 0x4191D0 g_win_count
// SYMBOL 0x4191CC g_win_same
extern char g_win_name[];
extern WORD g_win_count, g_win_same;
short sjis_strlen(char *s);
extern char g_msg_running[];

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

extern HWND   g_win_other;
extern char   g_class_name[], *g_window_title, *g_win_title;
void state_reset(void);
LRESULT CALLBACK window_proc(HWND w, UINT m, WPARAM wp, LPARAM lp);
void mem_init(void), mem_free_all(void);
void rect_set(RECT *r, int x, int y, int w, int h);
extern DWORD  g_wnd_style;
extern WNDENUMPROC g_win_proc;
void input_poll(void);
extern WORD   g_win_found, g_frame_h, g_screen_w, g_screen_h;
extern char   g_ask_256[], g_ask_reboot[];
extern HINSTANCE g_hinst;
BOOL CALLBACK win_enum(HWND w, LPARAM lp);

// FUNCTION 0x40E890
BOOL CALLBACK win_enum(HWND w, LPARAM lp)
{
    short i;
    WORD same;

    GetWindowText(w, g_win_name, 80);
    g_win_name[GetWindowTextLength(w)] = 0;
    g_win_count += same = 1;
    for (i = 0; i < sjis_strlen(g_window_title); i++) {
        if (g_window_title[i] != g_win_name[i]) {
            same = 0;
            break;
        }
    }
    if (same == 1) {
        g_win_same++;
        g_win_other = w;
        g_win_found = 1;
    }
    return g_win_found == 0;
}

