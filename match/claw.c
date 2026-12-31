/* Claw marks and blood drawn one picture after another; the fade that ends a looping effect */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D960 g_se_sem
// SYMBOL 0x41D870 g_se_on
// SYMBOL 0x41A56C g_wave
// SYMBOL 0x41DB60 g_wave_vol
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x408230 pak_load
// SYMBOL 0x4121B0 str_format
extern HANDLE   g_se_sem;
extern WORD     g_se_on, g_fade_steps;
extern HWAVEOUT g_wave;
extern DWORD    g_wave_vol;

void    trans_cut(void), bg_free(void), bg_load(BYTE no), pal_apply(void), pal_dim(void);
void    fade_out(short n), pal_fade_out(short n), pal_mix_text(short a, short b);
void    screen_clear_front(HGLOBAL h);
void    se_load(BYTE no), se_play(WORD loops, WORD param), se_stop(void), se_free(void), se_fade(void);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n), wait_ticks(short n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
void    rect_fill(HGLOBAL h, short x0, short y0, short x1, short y1, short col);

#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }

// FUNCTION 0x409F70
void claw_1(void)
{
    HGLOBAL h;
    DWORD   size, t;
    char    name[80];
    short   i;

    trans_cut();
    fade_out(3);
    bg_free();
    screen_clear_front(g_front_buffer);
    SE(se_load(18));
    SE(se_play(1, 0));
    for (i = 0; i < 4; i++) {
        t = tick_now();
        str_format(name, "CLAW%02dW.LFG", i + 1);
        h = pak_load(name, &size);
        lfg_draw(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_apply();
        wait_since(t, 2);
        present_all(0);
    }
    pal_fade_out(1);
    SE(se_fade());
    SE(se_free());
    bg_load(0);
    screen_clear_front(g_front_buffer);
    pal_mix_text(g_fade_steps, 0);
}

// FUNCTION 0x40A0E0
void blood(void)
{
    HGLOBAL h;
    DWORD   size, t;
    char    name[80];
    short   i;

    trans_cut();
    fade_out(3);
    bg_free();
    screen_clear_front(g_front_buffer);
    for (i = 0; i < 4; i++) {
        t = tick_now();
        str_format(name, "BLDW%1d.LFG", i);
        h = pak_load(name, &size);
        lfg_draw(g_front_buffer, h, 0, 0);
        handle_free(&h);
        pal_apply();
        wait_since(t, 2);
        present_all(0);
    }
    t = tick_now();
    bg_load(40);
    trans_cut();
    wait_since(t, 60);
    pal_dim();
}
