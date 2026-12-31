/* Pictures kept in memory, event pictures, dimmed palette */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// ?SYMBOL 0x418920 g_chr_image
// SYMBOL 0x4121B0 str_format
// SYMBOL 0x408230 pak_load
// SYMBOL 0x40D170 handle_free
// SYMBOL 0x406A20 bg_free
// SYMBOL 0x40D620 buffer_clear
// SYMBOL 0x407580 lfg_draw
// SYMBOL 0x40D420 pal_copy
// SYMBOL 0x4132D0 pal_apply
// SYMBOL 0x413320 pal_black
// SYMBOL 0x413100 pal_fade_in
// SYMBOL 0x413170 pal_fade_out
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D75C g_pal_shown
// ?SYMBOL 0x4134C0 g_pal_vis21
// ?SYMBOL 0x4134F0 g_pal_vis28
// SYMBOL 0x41D6F0 g_pal_chr
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41DA4C g_skip

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_chr_image[8];
extern Pal     g_pal_target[16];
extern BYTE    g_pal_shown;
extern BYTE    g_pal_vis21[16][3], g_pal_vis28[16][3];
extern Pal     g_pal_chr[16];
extern WORD    g_chr_x[];

void    chr_free(BYTE no);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
void    bg_free(void);
void    buffer_clear(HGLOBAL h);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    pal_copy(Pal *d, Pal *s);
void    pal_apply(void);
void    pal_black(void);
void    pal_fade_in(short n);
void    pal_fade_out(short n);

// SYMBOL 0x41D8D0 g_pal_41D8D0
// SYMBOL 0x406CA0 fx_406CA0
// SYMBOL 0x417460 g_chr_x
// SYMBOL 0x402C10 chr_order
extern Pal g_pal_41D8D0[16];
void fx_406CA0(BYTE no, int flag);
void chr_order(void);

// FUNCTION 0x40E580
void cg_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.a56 = 0xFF;
    if (g_state.cg_no != (BYTE)no) {
        g_state.cg_no = (BYTE)no;
        g_state.a57 = 0;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[80 + (no >> 3)] |= 1 << (no & 7);
            str_format(name, "H%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
        pal_copy(g_pal_41D8D0, g_pal_target);
        if (g_state.flags[102]) {
            fx_406CA0(g_state.flags[102], 0);
            g_state.flags[102] = 0;
        }
    }
}

extern int ctx_vis_load_0;
// FUNCTION 0x40E690
void vis_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.cg_no = 0xFF;
    if ((BYTE)no != g_state.a56) {
        g_state.a56 = (BYTE)no;
        g_state.a57 = 0;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[70 + (no >> 3)] |= 1 << (no & 7);
            str_format(name, "V%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
        pal_copy(g_pal_41D8D0, g_pal_target);
        if (g_state.flags[102]) {
            fx_406CA0(g_state.flags[102], 0);
            g_state.flags[102] = 0;
        }
    }
}

// FUNCTION 0x402B40
void chr_show(BYTE pos, BYTE no)
{
    char    name[256];
    DWORD   size;
    HGLOBAL h;

    if (no != 0xFF) {
        str_format(name, "C%02x.LFG", no);
        h = pak_load(name, &size);
        lfg_draw(g_back_buffer, h, g_chr_x[pos], 0);
        handle_free(&h);
        pal_copy(g_pal_target, g_pal_chr);
        g_pal_target[15].b = 0xFF;
        g_pal_target[15].g = 0xFF;
        g_pal_target[15].r = 0xFF;
        (&g_state.chr_r)[pos] = no;
        (&g_state.old_r)[pos] = 0xFF;
        chr_order();
        (&g_state.old_r)[pos] = 2;
    }
}

// FUNCTION 0x402C10
void chr_order(void)
{
    DWORD k, n, i, c;

    n = 0;
    for (i = 0; i < 3; i++)
        if ((&g_state.old_r)[i] != 0xFF)
            n++;
    if (n) {
        for (k = 0; (DWORD)n > (DWORD)k; k++) {
            for (;;) {
                c = 0;
                for (i = 0; i < 3; i++)
                    if ((&g_state.old_r)[i] == (BYTE)k)
                        c++;
                if (c)
                    break;
                for (i = 0; i < 3; i++)
                    if ((&g_state.old_r)[i] > (BYTE)k && (&g_state.old_r)[i] != 0xFF)
                        (&g_state.old_r)[i]--;
            }
        }
    }
}

// FUNCTION 0x412AA0
void pal_dim_in(short n)
{
    Pal   save[16];
    short i;

    if (g_pal_shown == 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_apply();
        else
            pal_fade_in(n);
        pal_copy(g_pal_target, save);
        g_pal_shown = 3;
    }
}

// FUNCTION 0x412B60
void fade_out(short n)
{
    Pal   save[16];
    short i;

    if (g_pal_shown != 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_black();
        else
            pal_fade_out(n);
        pal_copy(g_pal_target, save);
        g_pal_shown = 0;
    }
}
