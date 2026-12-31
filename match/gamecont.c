/* From the title menu into the game: pick a save, then run scenarios until one ends the game */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41D744 g_mode
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D820 g_slot
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x418BD0 g_resume_items
// SYMBOL 0x418288 g_on_flags

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal     g_pal_target[16];
extern State   g_kept;
extern WORD    g_mode, g_msg_end;
extern BYTE    g_slot;
extern HGLOBAL g_scn_event;
extern BYTE   *g_resume_items[], g_on_flags[];

short slot_menu(short kind);
short save_read(WORD n);
short menu_run(BYTE **items, short n, BYTE *flags, int def, int a, int b, int c);
void  flags_keep(void), state_return(short fade);
void  scn_load(BYTE no, BYTE start), event_run(void);
void  trans_cut(void), pal_apply(void), fade_out(short n), pal_fade_in(short n), pal_fade_out(short n);
void  screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h);

// FUNCTION 0x408B90
short game_continue(void)
{
    short r;
    short again;
    short resume;
    HMENU menu;

    if (g_mode == 1) {
        again = 1;
        resume = 0;
        while (again) {
            trans_cut();
            g_pal_target[4].r = g_pal_target[4].g = g_pal_target[4].b = 0xFF;
            g_state.menu_x = 260;
            g_state.menu_y = 120;
            r = slot_menu(0);
            if (r == -1)
                return 1;
            trans_cut();
            if (save_read(g_slot) == 1) {
                if (g_kept.flags[103] == 1) {
                    flags_keep();
                    again = 0;
                    continue;
                }
                g_state.menu_x = 236;
                g_state.menu_y = 120;
                r = menu_run(g_resume_items, 2, g_on_flags, 0, 1, 0, 1);
                if (r != -1) {
                    if (r == 0 && g_kept.flags[103] == 0)
                        resume = 1;
                    else
                        flags_keep();
                    again = 0;
                }
            } else {
                again = 0;
            }
        }
        fade_out(1);
        screen_clear_front(g_front_buffer);
        buffer_clear(g_back_buffer);
        pal_apply();
        if (!resume) {
            g_state.log_count = 0;
            g_state.flags[103] = 0;
            g_state.scn_no = 0xFF;
            scn_load(0, 1);
            g_state.a44 = ((WORD *)mem_lock(g_scn_event))[2];
            mem_unlock(g_scn_event);
            pal_fade_in(1);
        } else {
            state_return(0);
        }
    }
    while (g_msg_end != 1) {
        g_mode = 4;
        g_msg_end = 0;
        event_run();
    }
    menu = GetMenu(g_hwnd);
    EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
    DrawMenuBar(g_hwnd);
    pal_fade_out(1);
    return 0;
}
