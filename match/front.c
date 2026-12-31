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

extern Pal   g_pal_target[16];
extern WORD  g_low, g_bpp, g_fade_steps, g_mode, g_41BDA0, g_msg_end;
extern BYTE  g_pal_shown, g_41BD3A, g_disc_key[];
extern int   g_disc_drive;

void    pal_black(void), pal_dim(void), pal_apply(void), pal_save(void), pal_restore(void);
void    pal_white_out(short n), pal_white_in(short n), pal_fade_in(short n), pal_fade_out(short n);
void    pal_mix_nopresent(short a, short b);
void    rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    rect_copy(RECT *d, RECT *s);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
void    wait_ticks(short n), wait_confirm(void), input_clear(void);
void    cd_play_once(BYTE n), cd_stop(void), cd_pause_mark(void), cd_stop2(void);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n);
short   wait_since_key(DWORD t, short n);
void    screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
short   save_decode(BYTE *s);
short   opening_key(void);
void    trans_a_half(short n), trans_out(short n);
void    game_exit(char *msg), game_continue(void), next_time(void);
void    save_screen(void);
int     music_screen(void);
short   title_menu(short def);
char    ret_zero(void);
void    scn_free(BYTE no), chr_free(BYTE no), bg_free(void), se_stop(void), se_free(void);
short   opening_movie(void);
void    leaf_logo(void), gallery(void);

// ?FUNCTION 0x401360
short opening_movie(void)
{
    char    name[80];
    HGLOBAL pic[9];
    RECT    r;
    HGLOBAL h;
    DWORD   size, t;
    short   i, j, k, n, level;

    pal_black();
    t = tick_now();
    cd_play_once(15);
    if (wait_since_key(t, 30))
        return 0;
    input_clear();
    if (opening_key() == 1)
        return 0;
    screen_clear_front(g_front_buffer);
    h = pak_load("OP_V0.LFG", &size);
    lfg_draw(g_front_buffer, h, 0, 0);
    handle_free(&h);
    present_all(0);
    pump_messages();
    pal_fade_in(2);
    t = tick_now();
    if (wait_since_key(t, 240))
        return 0;
    pal_fade_out(2);
    t = tick_now();
    if (wait_since_key(t, 30))
        return 0;
    if (opening_key() == 1)
        return 0;
    screen_clear_front(g_front_buffer);
    h = pak_load("OP_V1.LFG", &size);
    lfg_draw(g_front_buffer, h, 0, 0);
    handle_free(&h);
    present_all(0);
    pump_messages();
    pal_fade_in(2);
    t = tick_now();
    if (wait_since_key(t, 240))
        return 0;
    pal_fade_out(2);
    t = tick_now();
    if (wait_since_key(t, 30))
        return 0;
    if (opening_key() == 1)
        return 0;
    screen_clear_front(g_front_buffer);
    for (k = 0; k < 9; k++) {
        int m = k;

        str_format(name, "OP_L%d.LFG", m);
        pic[m] = pak_load(name, &size);
    }
    level = 0;
    t = tick_now();
    for (n = 0; n < 6; n++) {
        for (i = 0; i < 3; i++) {
            lfg_draw(g_front_buffer, pic[i], 0, 0);
            if (g_bpp > 8) {
                rect_copy(&r, &g_dirty_rect);
                if (level >= g_fade_steps)
                    present_all(&g_dirty_rect);
            } else {
                present_all(&g_dirty_rect);
            }
            pump_messages();
            for (j = 0; j < 8; j++) {
                if (level < g_fade_steps) {
                    level++;
                    pal_mix_nopresent(level, 0);
                    if (g_bpp > 8) {
                        rect_copy(&g_dirty_rect, &r);
                        present_all(&g_dirty_rect);
                    }
                }
                if (wait_since_key(t, 1)) {
                    g_pal_shown = 1;
                    pal_black();
                    for (k = 0; k < 9; k++)
                        handle_free(&pic[k]);
                    return 0;
                }
                t = tick_now();
            }
        }
    }
    g_pal_shown = 1;
    for (i = 0; i < 3; i++) {
        lfg_draw(g_front_buffer, pic[3 + i], 0, 0);
        present_all(&g_dirty_rect);
        pump_messages();
        for (j = 0; j < 8; j++) {
            if (wait_since_key(t, 1)) {
                pal_black();
                for (k = 0; k < 9; k++)
                    handle_free(&pic[k]);
                return 0;
            }
            t = tick_now();
        }
    }
    level = g_fade_steps + 72;
    for (n = 0; n < 6; n++) {
        for (i = 0; i < 3; i++) {
            lfg_draw(g_front_buffer, pic[6 + i], 0, 0);
            if (g_bpp <= 8) {
                present_all(&g_dirty_rect);
            } else {
                rect_copy(&r, &g_dirty_rect);
                if (level >= g_fade_steps)
                    present_all(&g_dirty_rect);
            }
            pump_messages();
            for (j = 0; j < 8; j++) {
                if (level > 0) {
                    level--;
                    if (level < g_fade_steps)
                        pal_mix_nopresent(level, 0);
                    if (g_bpp > 8) {
                        rect_copy(&g_dirty_rect, &r);
                        present_all(&g_dirty_rect);
                    }
                }
                if (wait_since_key(t, 1)) {
                    pal_black();
                    for (k = 0; k < 9; k++)
                        handle_free(&pic[k]);
                    return 0;
                }
                t = tick_now();
                if (level == 0) {
                    i = n = 10000;
                    break;
                }
            }
        }
    }
    g_pal_shown = 0;
    for (k = 0; k < 9; k++)
        handle_free(&pic[k]);
    buffer_clear(g_back_buffer);
    h = pak_load("TITLE0.LFG", &size);
    lfg_draw(g_back_buffer, h, 0, 0);
    handle_free(&h);
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    h = pak_load("TITLE.LFG", &size);
    lfg_draw(g_back_buffer, h, 0, 0);
    handle_free(&h);
    pal_fade_in(2);
    wait_ticks(120);
    trans_a_half(2);
    wait_confirm();
    pal_dim();
    return 1;
}

// ?FUNCTION 0x40E7F0
void leaf_logo(void)
{
    HGLOBAL h;
    DWORD   size, t;
    short   i;

    pal_black();
    rect_fill(g_front_buffer, 0, 0, 639, 399, 15);
    h = pak_load("LEAF.LFG", &size);
    lfg_draw(g_front_buffer, h, 80, 150);
    handle_free(&h);
    present_all(0);
    pal_save();
    for (i = 0; i < 16; i++)
        g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0;
    g_pal_target[5].r = g_pal_target[5].g = g_pal_target[5].b = 255;
    cd_play_once(0);
    pal_white_out(1);
    wait_ticks(120);
    pal_restore();
    pal_white_in(1);
    wait_ticks(120);
    if (g_low != 1) {
        for (i = 0; i < 640; i += 32) {
            rect_fill(g_front_buffer, i, 320, i + 31, 399, 0);
            rect_set(&g_dirty_rect, i, 320, (short)(i + 32), 400);
            present_all(&g_dirty_rect);
            rect_fill(g_front_buffer, 608 - i, 0, 639 - i, 80, 0);
            rect_set(&g_dirty_rect, (short)(608 - i), 0, (short)(640 - i), 80);
            present_all(&g_dirty_rect);
            wait_ticks(1);
        }
    } else {
        rect_fill(g_front_buffer, 0, 0, 639, 80, 5);
        rect_fill(g_front_buffer, 0, 320, 639, 399, 5);
        present_all(0);
        for (i = g_fade_steps; i >= 0; i--) {
            g_pal_target[5].r = g_pal_target[5].g = g_pal_target[5].b = i * 255 / g_fade_steps;
            t = tick_now();
            pal_apply();
            wait_since(t, 1);
        }
    }
    wait_ticks(360);
    pal_fade_out(1);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
}

extern int ctx_gallery_0,ctx_gallery_1,ctx_gallery_2,ctx_gallery_3,ctx_gallery_4,ctx_gallery_5,ctx_gallery_6,ctx_gallery_7,ctx_gallery_8,ctx_gallery_9,ctx_gallery_10,ctx_gallery_11,ctx_gallery_12,ctx_gallery_13,ctx_gallery_14,ctx_gallery_15,ctx_gallery_16,ctx_gallery_17,ctx_gallery_18,ctx_gallery_19,ctx_gallery_20,ctx_gallery_21;
// ?FUNCTION 0x40EA80
void gallery(void)
{
    HGLOBAL h;
    DWORD   size;
    BYTE    vis[10], hvs[10];
    char    name[32];
    BYTE   *p;
    short   i, j;

    pal_save();
    pal_black();
    memset(vis, 0, 10);
    memset(hvs, 0, 10);
    for (i = 0; i < 3; i++) {
        str_format(name, "MAX2_%02d.SAV", i);
        h = file_load(name, &size);
        p = mem_lock(h);
        if (save_decode(p) == 1) {
            for (j = 0; j < 10; j++)
                vis[j] |= p[j + 0x71];
            for (j = 0; j < 10; j++)
                hvs[j] |= p[j + 0x7B];
        }
        handle_free(&h);
    }
    for (i = 0; i < 80; i++) {
        if (i != 21 && i != 28 && (vis[(short)(i / 8)] & 1 << i % 8)) {
            buffer_clear(g_front_buffer);
            str_format(name, "VIS%02d.LFG", i);
            h = pak_load(name, &size);
            lfg_draw(g_front_buffer, h, 0, 0);
            handle_free(&h);
            present_all(0);
            pal_fade_in(2);
            wait_confirm();
            pal_fade_out(2);
        }
    }
    for (i = 0; i < 80; i++) {
        if (hvs[(short)(i / 8)] & 1 << i % 8) {
            buffer_clear(g_front_buffer);
            str_format(name, "HVS%02d.LFG", i);
            h = pak_load(name, &size);
            lfg_draw(g_front_buffer, h, 0, 0);
            handle_free(&h);
            present_all(0);
            pal_fade_in(2);
            wait_confirm();
            pal_fade_out(2);
        }
    }
    pal_restore();
}
