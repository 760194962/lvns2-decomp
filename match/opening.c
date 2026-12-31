/* Opening animations and the preview of the next game */
#include "match.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x4066E0 bg_load
// SYMBOL 0x401000 script_run
// SYMBOL 0x41DA28 g_can_skip
// ?SYMBOL 0x413A00 g_next_text
// ?SYMBOL 0x413A18 g_next_no
// ?SYMBOL 0x413A28 g_next_trans

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal   g_pal_target[16];
extern WORD  g_can_skip;
extern BYTE *g_next_text[];
extern short g_next_no[], g_next_trans[];

void    screen_clear_front(HGLOBAL h);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y);
void    present_all(RECT *r);
void    pal_apply(void);
void    pal_black(void);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n);
short   wait_since_key(int t, short n);
void    wait_ticks(short n);
void    se_play(WORD loops, WORD param);
void    se_wait(void);
void    bg_load(BYTE no);
void    trans_in(short n);
void    trans_out(short n);
void    script_run(short x, short y, BYTE *text, int col, int a, int b, int c);

extern int ctx_opening_0,ctx_opening_1,ctx_opening_2,ctx_opening_3,ctx_opening_4,ctx_opening_5,ctx_opening_6,ctx_opening_7,ctx_opening_8,ctx_opening_9,ctx_opening_10,ctx_opening_11,ctx_opening_12,ctx_opening_13,ctx_opening_14,ctx_opening_15,ctx_opening_16,ctx_opening_17,ctx_opening_18,ctx_opening_19,ctx_opening_20,ctx_opening_21,ctx_opening_22,ctx_opening_23,ctx_opening_24,ctx_opening_25,ctx_opening_26,ctx_opening_27,ctx_opening_28,ctx_opening_29,ctx_opening_30;
// ?FUNCTION 0x401000
void opening(void)
{
    char    name[80];
    HGLOBAL img[18];
    DWORD   size, t;
    short   i, w;

    screen_clear_front(g_front_buffer);
    for (i = 0; i < 18; i++) {
        str_format(name, "OP_S%02d.LFG", i);
        img[i] = pak_load(name, &size);
    }
    g_pal_target[1].r = 0x40;
    g_pal_target[1].g = 0x30;
    g_pal_target[1].b = 0xD0;
    pal_apply();
    for (i = 0; i < 18; i++) {
        t = tick_now();
        lfg_draw(g_front_buffer, img[i], 0, 160);
        g_pal_target[1].r = 0x40;
        g_pal_target[1].g = 0x30;
        g_pal_target[1].b = 0xD0;
        present_all(&g_dirty_rect);
        if (i == 4)
            se_play(1, 0);
        w = 12;
        if (i > 8)
            w = i + 4;
        wait_since(t, w);
        if (i == 13)
            break;
    }
    for (i = 0; i < 18; i++)
        handle_free(&img[i]);
    bg_load(37);
    se_wait();
}

// ?FUNCTION 0x401120
void opening2(void)
{
    char    name[80];
    HGLOBAL img[18];
    DWORD   size, t;
    short   i, n;

    for (i = 0; i < 18; i++) {
        str_format(name, "OP_S%02d.LFG", i);
        img[i] = pak_load(name, &size);
    }
    for (n = 0; n < 2; n++) {
        screen_clear_front(g_front_buffer);
        g_pal_target[1].r = 0x40;
        g_pal_target[1].g = 0x30;
        g_pal_target[1].b = 0xD0;
        pal_apply();
        for (i = 0; i < 18; i++) {
            t = tick_now();
            lfg_draw(g_front_buffer, img[i], 0, 160);
            g_pal_target[1].r = 0x40;
            g_pal_target[1].g = 0x30;
            g_pal_target[1].b = 0xD0;
            present_all(&g_dirty_rect);
            if (i == 4)
                se_play(1, 0);
            wait_since(t, 12);
        }
        pal_black();
        se_wait();
        wait_ticks(30);
    }
    screen_clear_front(g_front_buffer);
    pal_apply();
    for (i = 0; i < 18; i++)
        handle_free(&img[i]);
}

extern int ctx_opening_key_0,ctx_opening_key_1,ctx_opening_key_2,ctx_opening_key_3,ctx_opening_key_4,ctx_opening_key_5,ctx_opening_key_6,ctx_opening_key_7,ctx_opening_key_8,ctx_opening_key_9,ctx_opening_key_10,ctx_opening_key_11,ctx_opening_key_12,ctx_opening_key_13,ctx_opening_key_14,ctx_opening_key_15,ctx_opening_key_16,ctx_opening_key_17,ctx_opening_key_18,ctx_opening_key_19,ctx_opening_key_20,ctx_opening_key_21;
// ?FUNCTION 0x401260
short opening_key(void)
{
    char    name[80];
    HGLOBAL img[18];
    DWORD   size, t;
    short   i, hit;

    screen_clear_front(g_front_buffer);
    for (i = 0; i < 18; i++) {
        str_format(name, "OP_S%02d.LFG", i);
        img[i] = pak_load(name, &size);
    }
    g_pal_target[1].r = 0x40;
    g_pal_target[1].g = 0x30;
    g_pal_target[1].b = 0xD0;
    pal_apply();
    for (i = 0; i < 18; i++) {
        t = tick_now();
        lfg_draw(g_front_buffer, img[i], 0, 160);
        g_pal_target[1].r = 0x40;
        g_pal_target[1].g = 0x30;
        g_pal_target[1].b = 0xD0;
        present_all(&g_dirty_rect);
        hit = wait_since_key(t, 12);
        if (hit)
            break;
    }
    pal_black();
    for (i = 0; i < 18; i++)
        handle_free(&img[i]);
    return hit;
}

// ?FUNCTION 0x404B60
void next_time(void)
{
    char    name[80];
    DWORD   size, t;
    HGLOBAL h;
    short   i;

    wait_ticks(240);
    g_can_skip = 0;
    for (i = 0; i < 5; i++) {
        script_run(16, 10, g_next_text[i], 15, 0, 1, 0);
        screen_clear_front(g_front_buffer);
        wait_ticks(90);
    }
    wait_ticks(180);
    for (i = 0; i < 8; i++) {
        t = tick_now();
        str_format(name, "NEXT%02d.LFG", g_next_no[i]);
        h = pak_load(name, &size);
        lfg_draw(g_back_buffer, h, 0, 0);
        handle_free(&h);
        trans_in(g_next_trans[i]);
        wait_since(t, 480);
        trans_out(g_next_trans[i]);
        screen_clear_front(g_front_buffer);
    }
}
