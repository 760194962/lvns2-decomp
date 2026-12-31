/* The disc check, the opening and the title loop */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D744 g_mode
// SYMBOL 0x41D9C0 g_41D9C0
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D8CC g_41D8CC
// SYMBOL 0x418218 g_disc_key
// SYMBOL 0x41A55C g_disc_drive
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D960 g_se_sem
// SYMBOL 0x41D872 g_cd_thread

extern WORD   g_mode, g_41D9C0, g_msg_end, g_cd_thread;
extern BYTE   g_41D8CC, g_disc_key[];
extern int    g_disc_drive;
extern HANDLE g_cd_sem, g_se_sem;

void    pal_black(void), pal_dim(void), pal_fade_in(short n);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
void    wait_confirm(void);
void    cd_stop(void), cd_pause_mark(void), cd_stop2(void);
void    screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void    str_format(char *out, char *fmt, ...);
void    trans_a_half(BYTE n), trans_out(short n), trans_cut(void);
void    game_exit(char *msg), save_screen(void), leaf_logo(void), gallery(void);
int     music_screen(void);
short   title_menu(short def), opening_movie(void), game_continue(void);
char    ret_zero(void);
void    scn_free(BYTE no), bg_free(void), se_stop(void), se_free(void);

#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }
#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }

extern int ctx_game_main_0,ctx_game_main_1,ctx_game_main_2,ctx_game_main_3,ctx_game_main_4;
// FUNCTION 0x4085B0
void game_main(void)
{
    HGLOBAL h;
    DWORD size;
    char path[80];
    OFSTRUCT of;
    HFILE f;
    int i;
    short ok;
    short def;
    short shown;


    g_mode = 3;
    g_skip = 0;
    g_41D9C0 = 4;
    g_state.scn_no = 0xFF;
    ok = 0;
    buffer_clear(g_front_buffer);
    buffer_clear(g_back_buffer);
    pal_black();
    g_disc_key[0] += 0x7D;
    g_disc_key[1] -= 0x1D;
    g_disc_key[2] -= 0x3F;
    g_disc_key[3] -= 0x42;
    g_disc_key[4] -= 0x59;
    g_disc_key[5] -= 0x2A;
    g_disc_key[6] += 0x7F;
    g_disc_key[7] -= 0x5E;
    g_disc_key[8] -= 0x09;
    g_disc_key[9] += 0x09;
    while (1) {
        for (i = 0; i < 26; i++) {
            str_format(path, "%c:\\", 'A' + i);
            if ((WORD)GetDriveType(path) == DRIVE_CDROM) {
                str_format(path, "%c:\\%s", 'A' + i, g_disc_key);
                f = OpenFile(path, &of, OF_READ);
                if (f != HFILE_ERROR) {
                    ok = 1;
                    g_disc_drive = i;
                }
                _lclose(f);
            }
            if (ok == 1)
                break;
        }
        if (ok == 1)
            break;
        if (MessageBox(g_hwnd, "\202b\202c\201|\202q\202n\202l\203h\203\211\203C\203u\202\311\n\n\201u\215\255\201v\202b\202c\202\360\203Z\203b\203g\202\265\202\304\211\272\202\263\202\242", "\201u\215\255\201v\202\252\216\300\215s\202\305\202\253\202\334\202\271\202\361", MB_OKCANCEL | MB_ICONHAND) == IDCANCEL)
            game_exit(0);
    }
    def = 0;
    leaf_logo();
    shown = opening_movie();
    g_mode = 0;
    g_skip = 0;
    while (1) {
        g_41D9C0 = 4;
        if (!shown) {
            pal_black();
            buffer_clear(g_back_buffer);
            h = pak_load("OP2_BACK.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            h = pak_load("TITLE.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            h = pak_load("TITLE2.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            buffer_copy(g_front_buffer, g_back_buffer);
            shown = 1;
            present_all(0);
            pal_fade_in(2);
            wait_confirm();
            h = pak_load("TITLE2_.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            trans_a_half(2);
            pal_dim();
        }
        def = title_menu(def);
        g_41D8CC = ret_zero();
        if (def == 3) {
            trans_out(5);
            CD(cd_stop());
            screen_clear_front(g_front_buffer);
            game_exit(0);
        }
        switch (def) {
        case 0:
            CD(cd_stop2());
            h = pak_load("TITLE_.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            trans_a_half(2);
            g_mode = 1;
            g_skip = 0;
            g_msg_end = 0;
            shown = game_continue();
            g_mode = 0;
            g_skip = 0;
            scn_free(0xFF);
            bg_free();
            SE(se_stop());
            SE(se_free());
            CD(cd_pause_mark());
            CD(cd_stop2());
            if (!shown) {
                screen_clear_front(g_front_buffer);
                buffer_clear(g_back_buffer);
            } else {
                trans_cut();
                h = pak_load("TITLE.LFG", &size);
                lfg_draw(g_back_buffer, h, 0, 0);
                handle_free(&h);
                trans_a_half(2);
            }
            break;
        case 1:
            h = pak_load("TITLE_.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            trans_a_half(2);
            save_screen();
            h = pak_load("TITLE.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            trans_a_half(2);
            break;
        case 2:
            trans_out(5);
            shown = 0;
            CD(cd_stop());
            gallery();
            break;
        case 3:
            break;
        case 4:
            trans_out(5);
            shown = 0;
            music_screen();
            break;
        }
    }
}
