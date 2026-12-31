/* The right-click menu */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x4186C8 g_rclick_flags
// SYMBOL 0x418C40 g_rclick_items
// SYMBOL 0x418C58 g_ask_load
// SYMBOL 0x418C68 g_ask_save
// SYMBOL 0x418C78 g_ask_back
// SYMBOL 0x418C98 g_ask_title
// SYMBOL 0x418CB0 g_text_saved
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41B5F0 g_keep_b
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D960 g_se_sem
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x4099C0 log_view

extern State   g_kept, g_keep_b;
extern WORD    g_cd_thread;
extern HANDLE  g_cd_sem, g_se_sem;
extern WORD    g_msg_end;
extern BYTE    g_slot, g_save_valid;
extern HGLOBAL g_scn_event;
extern BYTE   *g_rclick_items[], g_rclick_flags[];
extern BYTE    g_ask_load[], g_ask_save[], g_ask_back[], g_ask_title[], g_text_saved[];

BYTE *script_run(short x, short y, BYTE *text, int col, int a, int b, int c);
short menu_run(BYTE **items, short n, BYTE *flags, short def, int a, int b, int c);
short slot_menu(short kind);
void  trans_cut(void);
char  ask_yesno(BYTE *text);
void  buffer_copy(HGLOBAL dst, HGLOBAL src);
void  present_all(RECT *r);
void  pal_undim(void), pal_dim(void), wait_confirm(void);
void  trans_out(short n);
short save_read(WORD n);
void  save_write(WORD n);
void  state_return(short fade), flags_keep(void), log_view(void);
void  cd_stop(void), se_stop(void), se_free(void);
void  scn_load(BYTE no, BYTE start);

#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }
#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }

// FUNCTION 0x40B540
void rclick_menu(void)
{
    short cur, again;

    g_rclick_flags[4] = g_save_valid ? 1 : 0;
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    cur = 0;
    again = 1;
    while (again) {
        g_state.menu_x = 224;
        g_state.menu_y = 80;
        cur = menu_run(g_rclick_items, 6, g_rclick_flags, cur, 1, 0, 1);
        if (cur == -1) {
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            break;
        }
        switch (cur) {
        case 0:
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            pal_undim();
            wait_confirm();
            pal_dim();
            again = 0;
            break;
        case 1:
            trans_cut();
            if (slot_menu(0) != -1) {
                trans_cut();
                if (ask_yesno(g_ask_load)) {
                    trans_out(6);
                    if (save_read(g_slot) == 1) {
                        if (!g_kept.flags[103]) {
                            state_return(0);
                        } else {
                            CD(cd_stop());
                            SE(se_stop());
                            SE(se_free());
                            flags_keep();
                            g_state.log_count = 0xFF;
                            g_state.scn_no = 0xFF;
                            scn_load(0, 1);
                            g_state.a44 = ((WORD *)mem_lock(g_scn_event))[2];
                            mem_unlock(g_scn_event);
                        }
                    } else {
                        CD(cd_stop());
                        SE(se_stop());
                        SE(se_free());
                        g_state.log_count = 0;
                        g_state.scn_no = 0xFF;
                        scn_load(0, 1);
                        g_state.a44 = ((WORD *)mem_lock(g_scn_event))[2];
                        mem_unlock(g_scn_event);
                    }
                    g_msg_end = 2;
                    again = 0;
                }
            }
            trans_cut();
            break;
        case 2:
            trans_cut();
            if (slot_menu(1) != -1) {
                trans_cut();
                if (ask_yesno(g_ask_save)) {
                    g_keep_b.flags[114] = 0;
                    save_write(g_slot);
                    buffer_copy(g_front_buffer, g_back_buffer);
                    present_all(0);
                    g_state.menu_x = 216;
                    g_state.menu_y = 160;
                    script_run(216, 160, g_text_saved, 15, 0, 0, 0);
                    present_all(&g_dirty_rect);
                    wait_confirm();
                    buffer_copy(g_front_buffer, g_back_buffer);
                    present_all(0);
                }
            }
            trans_cut();
            break;
        case 3:
            log_view();
            break;
        case 4:
            if (ask_yesno(g_ask_back)) {
                again = 0;
                CD(cd_stop());
                SE(se_stop());
                SE(se_free());
                state_return(1);
                g_msg_end = 2;
            }
            break;
        case 5:
            if (ask_yesno(g_ask_title)) {
                trans_out(6);
                g_msg_end = 1;
                again = 0;
            }
            break;
        }
    }
    g_state.menu_x = 16;
    g_state.menu_y = 10;
}
