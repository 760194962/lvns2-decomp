/* Fade from one palette to another */
#include "match.h"

// SYMBOL 0x41D75C g_pal_shown
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x41A4E0 g_bpp
// SYMBOL 0x4132D0 pal_apply
// SYMBOL 0x40D420 pal_copy
// SYMBOL 0x40D9F0 tick_now
// SYMBOL 0x40DA00 wait_since
// SYMBOL 0x40DB70 present_all
// SYMBOL 0x41D770 g_pal_now
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41A574 g_hpal

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_now[32], g_pal_target[16];
extern HPALETTE g_hpal;
extern BYTE     g_pal_shown;
extern WORD     g_fade_steps, g_bpp;

void  pal_apply(void);
void  pal_copy(Pal *d, Pal *s);
void  present_all(int now);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);

// FUNCTION 0x412900
void pal_fade_to(Pal *from, Pal *to, short n)
{
    int   i, j;
    DWORD t;
    BYTE  c;
    Pal  *p, *q, *d;

#define MIX(c) (BYTE)((to[j].c * (g_fade_steps - i) + from[j].c * i) / g_fade_steps)
    if (g_skip) {
        pal_copy(g_pal_target, to);
        pal_apply();
        return;
    }
    for (i = g_fade_steps; i >= 0; i--) {
        t = tick_now();
        for (j = 0; j < 15; j++) {
            c = MIX(r);
            if (g_pal_shown == 3)
                c = c * 10 / 15;
            g_pal_now[j].r = c;
            c = MIX(g);
            if (g_pal_shown == 3)
                c = c * 10 / 15;
            g_pal_now[j].g = c;
            c = MIX(b);
            if (g_pal_shown == 3)
                c = c * 10 / 15;
            g_pal_now[j].b = c;
        }
        g_pal_now[15].r = g_pal_now[15].g = g_pal_now[15].b = 0xFF;
        AnimatePalette(g_hpal, 0, 32, (PALETTEENTRY *)g_pal_now);
        if (g_bpp > 8)
            present_all(0);
        wait_since(t, n);
    }
}
