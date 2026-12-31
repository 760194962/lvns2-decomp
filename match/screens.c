/* Credits, continue, save and music screens; choices; the sound dialog */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41B5F0 g_keep_b
// SYMBOL 0x41D734 g_hwnd
// SYMBOL 0x41D744 g_mode
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D820 g_slot
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x40C010 scn_vars_init
// SYMBOL 0x401000 script_run
// SYMBOL 0x40B990 menu_run
// SYMBOL 0x417DF0 g_credits_text
// SYMBOL 0x418160 g_credits_bg
// ?SYMBOL 0x4149A8 g_slot_items
// ?SYMBOL 0x4149F0 g_on_flags
// ?SYMBOL 0x4149E8 g_resume_items
// ?SYMBOL 0x4149F8 g_save_title
// ?SYMBOL 0x414AC8 g_save_items
// SYMBOL 0x418E58 g_save_ask
// ?SYMBOL 0x414AE4 g_save_flags
// SYMBOL 0x418E30 g_save_done
// SYMBOL 0x418E78 g_music_title
// SYMBOL 0x418E98 g_music_now
// SYMBOL 0x418EA8 g_music_pick
// SYMBOL 0x418EB8 g_music_by
// SYMBOL 0x418F60 g_music_items
// SYMBOL 0x4182EC g_music_flags
// ?SYMBOL 0x413B10 g_music_tracks

typedef struct { BYTE r, g, b, f; } Pal;

// SYMBOL 0x41D8CE g_skip_on

extern State   g_kept, g_keep_b;
extern WORD    g_mode, g_msg_end, g_music_on, g_se_on, g_skip_on;
extern BYTE    g_slot, g_pal_shown, g_save_valid;
extern Pal     g_pal_target[16];
extern HGLOBAL g_scn_event, g_scn_text;
extern BYTE    g_credits_text[], g_credits_bg[], g_save_title[], g_save_done[];
extern BYTE    g_music_title[], g_music_now[], g_music_pick[], g_music_by[], g_music_tracks[];
extern BYTE   *g_slot_items[], *g_resume_items[], *g_save_items[], *g_music_items[], *g_save_ask[];
extern BYTE    g_on_flags[], g_save_flags[], g_music_flags[];

BYTE *script_run(short x, short y, BYTE *text, int col, int a, int b, int c);
short menu_run(BYTE **items, short n, BYTE *flags, int def, int a, int b);
BYTE  ask_yesno(BYTE *text);
void  pal_undim(void), pal_dim(void), pal_black(void), pal_apply(void), fade_out(void);
void  pal_fade_out(short n), pal_fade_in(short n);
void  wait_ticks(short n), wait_since(DWORD t, short n), wait_confirm(void);
DWORD tick_now(void);
void  cd_pause_mark(void), cd_stop(void), cd_stop2(void), cd_play_once(BYTE n);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void  bg_load(BYTE no), vis_load(WORD no), present_all(RECT *r);
void  trans_in(short n), trans_out(short n);
short save_read(WORD n);
void  save_write(WORD n);
void  flags_keep(void), state_return(short fade), state_keep_b(void);
void  scn_load(BYTE no, BYTE start), scn_vars_init(void);
void  bgm_line_show(WORD n, WORD y);
void  log_add(BYTE msg);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);

// FUNCTION 0x405550
BOOL CALLBACK sound_dialog_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        SendDlgItemMessage(hwnd, 0x3EB, BM_SETCHECK, g_music_on == 1, 0);
        SendDlgItemMessage(hwnd, 0x3EA, BM_SETCHECK, g_se_on == 1, 0);
        SendDlgItemMessage(hwnd, 0x3EC, BM_SETCHECK, g_skip_on == 1, 0);
        return 1;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            g_music_on = SendDlgItemMessage(hwnd, 0x3EB, BM_GETCHECK, 0, 0) ? 1 : 0;
            g_se_on = SendDlgItemMessage(hwnd, 0x3EA, BM_GETCHECK, 0, 0) ? 1 : 0;
            g_skip_on = SendDlgItemMessage(hwnd, 0x3EC, BM_GETCHECK, 0, 0) ? 1 : 0;
            EndDialog(hwnd, 0);
            return 1;
        case IDCANCEL:
            EndDialog(hwnd, 0);
            return 1;
        case 0x3EA:
        case 0x3EB:
        case 0x3EC:
            return 1;
        }
        break;
    }
    return 0;
}

extern int ctx_credits_0,ctx_credits_1,ctx_credits_2,ctx_credits_3,ctx_credits_4,ctx_credits_5,ctx_credits_6,ctx_credits_7,ctx_credits_8,ctx_credits_9,ctx_credits_10,ctx_credits_11,ctx_credits_12,ctx_credits_13;
// FUNCTION 0x407BF0
void credits(WORD track)
{
    BYTE *p;
    DWORD t;
    short i;

    g_mode = 6;
    g_skip = 0;
    if (g_pal_shown == 3)
        pal_undim();
    wait_ticks(120);
    pal_fade_out(2);
    cd_pause_mark();
    cd_stop2();
    wait_ticks(60);
    cd_play_once((BYTE)track);
    pal_black();
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    p = g_credits_text;
    t = tick_now();
    for (i = 0; i < 14; i++) {
        bg_load(g_credits_bg[i]);
        buffer_copy(g_front_buffer, g_back_buffer);
        present_all(0);
        wait_since(t, 120);
        t = tick_now();
        pal_fade_in(1);
        wait_since(t, 280);
        t = tick_now();
        pal_dim();
        wait_since(t, 80);
        t = tick_now();
        while (*p != '#') {
            p = script_run(160, 150, p, 15, 0, 0, 0);
            present_all(&g_dirty_rect);
        }
        p++;
        if (i == 13)
            break;
        wait_since(t, 560);
        t = tick_now();
        fade_out();
    }
    wait_confirm();
    fade_out();
    wait_ticks(80);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    cd_pause_mark();
    cd_stop2();
}

// ?FUNCTION 0x40E600
void game_continue(void)
{
    HMENU menu;
    short r, again;

    if (g_mode == 1) {
        again = 1;
        while (again) {
            pal_black();
            screen_clear_front(g_front_buffer);
            /* one of the three has to be a signed char: with three equal constants 260 moves out of the loop */
            g_pal_target[4].b = 0xFF;
            g_pal_target[4].g = 0xFF;
            *(char *)&g_pal_target[4].r = -1;
            g_state.menu_x = 260;
            g_state.menu_y = 120;
            r = menu_run(g_slot_items, 3, g_on_flags, -1, 1, 0);
            fade_out();
            if (r == -1)
                return;
            g_slot = (BYTE)r;
            screen_clear_front(g_front_buffer);
            if (save_read(g_slot) == 1) {
                if (g_kept.flags[10] == 1) {
                    flags_keep();
                } else {
                    g_state.menu_x = 236;
                    g_state.menu_y = 120;
                    r = menu_run(g_resume_items, 2, g_on_flags, -1, 1, 0);
                    fade_out();
                    screen_clear_front(g_front_buffer);
                    pal_apply();
                    if (r == -1)
                        continue;
                    if (r == 0 && g_kept.flags[10] == 0) {
                        state_return(0);
                        again = 0;
                        continue;
                    }
                    flags_keep();
                }
            } else {
                pal_apply();
            }
            g_state.scn_no = 0xFF;
            g_state.log_count = 0;
            scn_load(0, 1);
            g_state.a44 = ((WORD *)mem_lock(g_scn_event))[2];
            mem_unlock(g_scn_event);
            pal_fade_in(1);
            again = 0;
        }
    }
    while (g_msg_end != 1) {
        g_mode = 4;
        g_msg_end = 0;
        scn_vars_init();
    }
    menu = GetMenu(g_hwnd);
    EnableMenuItem(menu, 0x9C5E, MF_GRAYED | MF_DISABLED);
    DrawMenuBar(g_hwnd);
    pal_fade_out(1);
}

// FUNCTION 0x4092A0
void save_screen(void)
{
    short r;

    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    g_state.menu_x = 120;
    g_state.menu_y = 160;
    script_run(120, 160, g_save_title, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    g_state.menu_x = 240;
    g_state.menu_y = 208;
    r = menu_run(g_save_items, 3, g_save_flags, -1, 1, 0);
    if (r != -1) {
        buffer_copy(g_front_buffer, g_back_buffer);
        present_all(0);
        if (ask_yesno(g_save_ask[r])) {
            state_keep_b();
            memset(g_keep_b.flags, 0, 90);
            g_keep_b.flags[10] = 1;
            save_write(r);
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            g_state.menu_x = 216;
            g_state.menu_y = 160;
            script_run(216, 160, g_save_done, 15, 0, 0, 0);
            present_all(&g_dirty_rect);
            wait_confirm();
        }
    }
    g_state.menu_x = 16;
    g_state.menu_y = 10;
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
}

// FUNCTION 0x4094D0
int music_screen(void)
{
    short i, r;

    i = 0;
    vis_load(17);
    cd_stop();
    cd_play_once(0);
    trans_in(0);
    wait_ticks(30);
    pal_dim();
    script_run(260, 32, g_music_title, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    script_run(96, 100, g_music_now, 15, 0, 0, 0);
    script_run(96, 130, g_music_by, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    bgm_line_show(0, 100);
    script_run(96, 200, g_music_pick, 15, 0, 0, 0);
    script_run(96, 230, g_music_by, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    bgm_line_show(0, 200);
    while ((r = menu_run(g_music_items, 3, g_music_flags, -1, 1, 0)) != -1) {
        switch (r) {
        case 0:
            if (--i < 0)
                i = 23;
            bgm_line_show(i, 200);
            break;
        case 1:
            bgm_line_show(i, 100);
            cd_stop();
            cd_play_once(g_music_tracks[i]);
            break;
        case 2:
            if (++i >= 24)
                i = 0;
            bgm_line_show(i, 200);
            break;
        }
    }
    trans_out(0);
    cd_stop();
    return 1;
}
