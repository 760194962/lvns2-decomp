/* Fade from one palette to another */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14,zp15,zp16,zp17,zp18,zp19,zp20,zp21,zp22,zp23,zp24,zp25,zp26,zp27,zp28,zp29;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23;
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

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12;
// FUNCTION 0x412900
void pal_fade_to(Pal *from, Pal *to, short n)
{
    int i;
    int j;
    int k;
    DWORD t;
    BYTE c;


#define MIX(c) (BYTE)((to[j].c * k + from[j].c * i) / g_fade_steps)
    if (g_skip) {
        pal_copy(g_pal_target, to);
        pal_apply();
        return;
    }
    for (i = g_fade_steps; i >= 0; i--) {
        t = tick_now();
        k = g_fade_steps - i;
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
