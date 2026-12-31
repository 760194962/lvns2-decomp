extern int z0,z1,z2,z3,z4,z5,z6;
/* The disc check, the Leaf logo, the opening and the title loop */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D830 g_pal_target
// ?SYMBOL 0x41BDA0 g_41BDA0
// ?SYMBOL 0x41BD3A g_41BD3A
// ?SYMBOL 0x4133D8 g_disc_key
// ?SYMBOL 0x41895C g_disc_drive
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D7F0 g_low
// ?SYMBOL 0x40EA80 gallery
// ?SYMBOL 0x40E7F0 leaf_logo
// ?SYMBOL 0x401360 opening_movie

typedef struct { BYTE r, g, b, f; } Pal;

short   opening_key(void);
void    present_all(RECT *r);
int     music_screen(void);
void    save_screen(void);
void    wait_ticks(short n), wait_confirm(void), input_clear(void);
extern WORD  g_low, g_bpp, g_fade_steps, g_mode, g_41BDA0, g_msg_end;
void    scn_free(BYTE no), chr_free(BYTE no), bg_free(void), se_stop(void), se_free(void);
short   save_decode(BYTE *s);
HGLOBAL pak_load(char *name, DWORD *size);
DWORD   tick_now(void);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    pal_black(void), pal_dim(void), pal_apply(void), pal_save(void), pal_restore(void);
extern int   g_disc_drive;
void    leaf_logo(void), gallery(void);
extern BYTE  g_pal_shown, g_41BD3A, g_disc_key[];
void    rect_copy(RECT *d, RECT *s);
void    pal_white_out(short n), pal_white_in(short n), pal_fade_in(short n), pal_fade_out(short n);
short   title_menu(short def);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
short   opening_movie(void);
char    ret_zero(void);
void    screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void    cd_play_once(BYTE n), cd_stop(void), cd_pause_mark(void), cd_stop2(void);
void    wait_since(DWORD t, short n);
void    pal_mix_nopresent(short a, short b);
extern Pal   g_pal_target[16];
short   wait_since_key(DWORD t, short n);
void    trans_a_half(short n), trans_out(short n);
void    game_exit(char *msg), game_continue(void), next_time(void);

// ?FUNCTION 0x4026A0
void game_main(void)
{
    HGLOBAL h;
    DWORD size;
    char path[80];
    OFSTRUCT of;
    HFILE f;
    int i;
    WORD ok;
    short def;
    short shown;
    WORD n;

    g_mode = 3;
    g_skip = 0;
    g_41BDA0 = 4;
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
        if (MessageBox(g_hwnd, "\202b\202c\201|\202q\202n\202l\203h\203\211\203C\203u\202\311\n\n\201u\216\264\201v\202b\202c\202\360\203Z\203b\203g\202\265\202\304\211\272\202\263\202\242", "\201u\216\264\201v\202\252\216\300\215s\202\305\202\253\202\334\202\271\202\361", MB_OKCANCEL | MB_ICONHAND) == IDCANCEL)
            game_exit(0);
    }
    def = 0;
    leaf_logo();
    shown = opening_movie();
    g_mode = 0;
    g_skip = 0;
    while (1) {
        g_41BDA0 = 4;
        if (!shown) {
            shown = 1;
            pal_black();
            buffer_clear(g_back_buffer);
            h = pak_load("TITLE0.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            h = pak_load("TITLE.LFG", &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            pal_fade_in(2);
            wait_confirm();
            pal_dim();
        }
        def = title_menu(def);
        g_41BD3A = ret_zero();
        if (def == 4) {
            trans_out(5);
            cd_stop();
            screen_clear_front(g_front_buffer);
            game_exit(0);
        }
        switch (def) {
        case 0:
            trans_out(5);
            shown = 0;
            cd_stop();
            g_mode = 1;
            g_skip = 0;
            g_msg_end = 0;
            game_continue();
            g_mode = 0;
            g_skip = 0;
            scn_free(0xFF);
            chr_free(0xFF);
            bg_free();
            se_stop();
            se_free();
            cd_pause_mark();
            cd_stop2();
            screen_clear_front(g_front_buffer);
            buffer_clear(g_back_buffer);
            break;
        case 1:
            save_screen();
            break;
        case 2:
            trans_out(5);
            shown = 0;
            cd_stop();
            gallery();
            break;
        case 3:
            trans_out(5);
            shown = 0;
            cd_stop();
            g_mode = 8;
            g_skip = 0;
            g_msg_end = 0;
            next_time();
            g_mode = 0;
            g_skip = 0;
            scn_free(0xFF);
            chr_free(0xFF);
            bg_free();
            se_stop();
            se_free();
            cd_pause_mark();
            cd_stop2();
            screen_clear_front(g_front_buffer);
            buffer_clear(g_back_buffer);
            break;
        case 5:
            trans_out(5);
            shown = 0;
            music_screen();
            break;
        }
    }
}
