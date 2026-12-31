/* The music screen */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14,zp15,zp16,zp17,zp18,zp19,zp20,zp21,zp22,zp23;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23,zq24,zq25,zq26;
#include "match.h"
#include "state.h"

// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D878 g_low2
// SYMBOL 0x418740 g_music_tracks
// SYMBOL 0x40B0A0 slot_menu

/* the CD is also used by the thread that polls it */
#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }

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
// SYMBOL 0x40C010 event_run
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

typedef struct { BYTE r, g, b, f; } Pal;

// SYMBOL 0x41D8CE g_skip_on

extern WORD   g_cd_thread, g_low2;
extern HANDLE g_cd_sem;
short slot_menu(short kind);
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
short menu_run(BYTE **items, short n, BYTE *flags, int def, int a, int b, int c);
BYTE  ask_yesno(BYTE *text);
void  pal_undim(void), pal_dim(void), pal_black(void), pal_apply(void), fade_out(short n);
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
void  scn_load(BYTE no, BYTE start), event_run(void);
void  bgm_line_show(WORD n, WORD y);
void  log_add(BYTE msg);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);

// FUNCTION 0x4094D0
int music_screen(void)
{
    short r;
    short i;


    i = 0;
    bg_load(8);
    CD(cd_stop());
    CD(cd_play_once(0));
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
    while ((r = menu_run(g_music_items, 3, g_music_flags, -1, 1, 0, 0)) != -1) {
        switch (r) {
        case 0:
            if (--i < 0)
                i = 25;
            bgm_line_show(i, 200);
            break;
        case 1:
            bgm_line_show(i, 100);
            CD(cd_stop());
            CD(cd_play_once(g_music_tracks[i]));
            break;
        case 2:
            if (++i >= 26)
                i = 0;
            bgm_line_show(i, 200);
            break;
        }
    }
    trans_out(0);
    CD(cd_stop());
    return 1;
}
