/* The palette of a background, and the colour filters laid over it */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x4175A8 g_bg_table
// SYMBOL 0x4187A8 g_pal_def_a
// SYMBOL 0x4187E8 g_pal_def_b
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D6F0 g_pal_chr
// SYMBOL 0x41D8D0 g_pal_41D8D0
// SYMBOL 0x40D420 pal_copy
// SYMBOL 0x412900 pal_fade_to

typedef struct { BYTE r, g, b, f; } Pal;
typedef struct { BYTE no, pal[3][3]; } BgEntry;

extern BgEntry g_bg_table[];
extern Pal     g_pal_def_a[16], g_pal_def_b[16], g_pal_target[16], g_pal_chr[16], g_pal_41D8D0[16];

void pal_copy(Pal *dst, Pal *src);
void pal_fade_to(Pal *from, Pal *to, short n);
void bg_pal_load(BYTE no, Pal *d);

// FUNCTION 0x406BD0
void bg_pal_load(BYTE no, Pal *d)
{
    short i;

    if (no >= 100 && (no < 150 || no == 197))
        pal_copy(d, g_pal_def_b);
    else
        pal_copy(d, g_pal_def_a);
    for (i = 0; i < 3; i++) {
        d[i + 1].r = g_bg_table[no].pal[i][0] * 255u / 15;
        d[i + 1].g = g_bg_table[no].pal[i][1] * 255u / 15;
        d[i + 1].b = g_bg_table[no].pal[i][2] * 255u / 15;
        d[i + 1].f = 1;
    }
    d[0].r = d[0].g = d[0].b = 0;
}

extern int ctx_fx_406CA0_0,ctx_fx_406CA0_1,ctx_fx_406CA0_2;
// FUNCTION 0x406CA0
void fx_406CA0(BYTE no, BYTE flag)
{
    Pal   pal[16];
    short i, y;

    if (g_state.a54 != 0xFF && no) {
        bg_pal_load(g_state.a54 % 50, pal);
        g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
    } else {
        pal_copy(pal, g_pal_41D8D0);
    }
    if (no == 0) {
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 1) {
        for (i = 0; i < 15; i++) {
            y = pal[i].g * 59 + pal[i].b * 11 + pal[i].r * 30;
            pal[i].r = pal[i].g = pal[i].b = (y + 50) / 100;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 2) {
        for (i = 0; i < 15; i++) {
            y = pal[i].g * 59 + pal[i].b * 11 + pal[i].r * 30;
            y = (y + 50) / 100;
            pal[i].r = y;
            pal[i].b = 0;
            pal[i].g = 0;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 3) {
        for (i = 0; i < 15; i++) {
            y = pal[i].g * 59 + pal[i].b * 11 + pal[i].r * 30;
            pal[i].g = (y + 50) / 100;
            pal[i].r = pal[i].b = 0;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 4) {
        for (i = 0; i < 15; i++) {
            y = pal[i].g * 59 + pal[i].b * 11 + pal[i].r * 30;
            pal[i].b = (y + 50) / 100;
            pal[i].r = pal[i].g = 0;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 5) {
        for (i = 0; i < 15; i++) {
            pal[i].r = 255 - pal[i].r;
            pal[i].g = 255 - pal[i].g;
            pal[i].b = 255 - pal[i].b;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    } else if (no == 6) {
        for (i = 0; i < 15; i++) {
            pal[i].r = pal[i].r * 10 / 15;
            pal[i].g = pal[i].g * 10 / 15;
            pal[i].b = pal[i].b * 10 / 15;
        }
        if (flag)
            pal_fade_to(g_pal_target, pal, 1);
        pal_copy(g_pal_target, pal);
        pal_copy(g_pal_chr, pal);
    }
    g_state.a57 = no;
}
