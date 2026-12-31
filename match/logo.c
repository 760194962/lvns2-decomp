/* The Leaf logo */
#include "match.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D872 g_cd_thread

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal    g_pal_target[16];
extern WORD   g_cd_thread;
extern HANDLE g_cd_sem;

void    pal_black(void), pal_apply(void), pal_copy(Pal *dst, Pal *src), pal_step(Pal *c, short n);
void    pal_white_out(short n), pal_white_in(short n), pal_fade_out(short n);
void    rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
void    cd_play(BYTE n);
DWORD   tick_now(void);
void    wait_ticks(short n), wait_since(DWORD t, short n);

#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }

extern int ctx_leaf_logo_0,ctx_leaf_logo_1,ctx_leaf_logo_2,ctx_leaf_logo_3,ctx_leaf_logo_4;
// FUNCTION 0x408DD0
void leaf_logo(void)
{
    Pal save[16];
    BYTE z;
    short n;
    short i;
    DWORD t;
    short k;
    HGLOBAL h;
    short y;
    DWORD size;


    pal_black();
    h = pak_load("LEAF.LFG", &size);
    rect_fill(g_front_buffer, 0, 0, 639, 399, 15);
    lfg_draw(g_front_buffer, h, 0, 0);
    handle_free(&h);
    present_all(0);
    pal_copy(save, g_pal_target);
    for (k = 0; k < 16; k++) {
        g_pal_target[k].r = 0;
        g_pal_target[k].g = 0;
        g_pal_target[k].b = 0;
    }
    CD(cd_play(0));
    pal_white_out(2);
    wait_ticks(30);
    pal_copy(g_pal_target, save);
    for (i = 5; i < 16; i++) {
        g_pal_target[i].r = 0xFF;
        g_pal_target[i].g = 0xFF;
        g_pal_target[i].b = 0xFF;
    }
    pal_white_in(2);
    for (n = 0; n < 80; n++) {
        t = tick_now();
        if (n == 50) {
            g_pal_target[14].r = 0xD0;
            g_pal_target[14].g = 0xD0;
            g_pal_target[14].b = 0xD0;
        }
        for (i = 5; i < 14; i++) {
            k = n + i - 20;
            if (k & 1)
                pal_step(&g_pal_target[i], k / 2);
        }
        pal_apply();
        wait_since(t, 5);
    }
    for (n = 0; n < 120; n += 6) {
        t = tick_now();
        for (i = 0; i < 6; i++) {
            y = n - i * 5;
            if (y >= 0) {
                rect_fill(g_front_buffer, 0, y, 639, y, 0);
                rect_fill(g_front_buffer, 0, 399 - y, 639, 399 - y, 0);
            }
        }
        wait_since(t, 1);
        present_all(0);
    }
    wait_ticks(90);
    pal_fade_out(2);
}
