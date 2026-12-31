/* Messages over a waving picture: wave in, wave out, both */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x41A54A g_rand_used
// SYMBOL 0x41A578 g_ov_active
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41D75C g_pal_shown

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal     g_pal_target[16];
extern WORD    g_fade_steps, g_rand_used, g_bpp;
extern BYTE    g_ov_active, g_pal_shown;
extern HGLOBAL g_scn_text;

void  pal_copy(Pal *dst, Pal *src);
void  pal_apply(void), pal_black(void), pal_dim_in(void);
void  pal_mix(short a, short b), pal_mix_text(short a, short b);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
void  msg_overlay_init(WORD x, WORD y, BYTE *p, WORD col, WORD shadow);
void  msg_overlay_step(void);
void  line_shift(BYTE *dst, BYTE *src, int n);
short sin_deg(short a);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  present_all(RECT *r);
void  bg_load(BYTE no), screen_clear_front(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);

extern int ctx_text_show_c_0,ctx_text_show_c_1,ctx_text_show_c_2,ctx_text_show_c_3,ctx_text_show_c_4,ctx_text_show_c_5,ctx_text_show_c_6,ctx_text_show_c_7,ctx_text_show_c_8,ctx_text_show_c_9,ctx_text_show_c_10,ctx_text_show_c_11,ctx_text_show_c_12,ctx_text_show_c_13,ctx_text_show_c_14,ctx_text_show_c_15,ctx_text_show_c_16,ctx_text_show_c_17,ctx_text_show_c_18,ctx_text_show_c_19,ctx_text_show_c_20;
// ?FUNCTION 0x40CFF0
void text_show_c(short id)
{
    Pal   save[16];
    BYTE *dst, *src, *p;
    DWORD t;
    int   off;
    short n, i, amp, phase, state;
    int m;

    pal_copy(save, g_pal_target);
    for (i = 0; i < 4; i++) {
        g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
        g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
        g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
    }
    for (i = 4; i < 8; i++) {
        g_pal_target[i].r = 0;
        g_pal_target[i].g = 0;
        g_pal_target[i].b = 0;
    }
    for (i = 8; i < 16; i++) {
        g_pal_target[i].r = 0xFF;
        g_pal_target[i].g = 0xFF;
        g_pal_target[i].b = 0xFF;
    }
    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    p = mem_wire(g_scn_text);
    p += ((WORD *)p)[id + 1];
    msg_overlay_init(16, 10, p, 15, 0);
    state = 0;
    phase = amp = 0;
    while (1) {
        t = tick_now();
        if (state == 0) {
            if (amp < 128)
                amp++;
            else
                amp = 128;
        } else {
            if (amp > 0)
                amp -= 2;
            else
                amp = 0;
        }
        for (i = 0, off = 0; i < 400; i++, off += 640) {
            n = sin_deg(phase + i) * amp >> 15;
            line_shift(dst + off, src + off, n);
        }
        phase += 2;
        if (phase >= 360)
            phase = 0;
        if (!g_ov_active) {
            if (g_skip == 1)
                break;
            if (state == 0)
                state = 1;
            else if (state == 1 && amp == 0)
                break;
        } else {
            msg_overlay_step();
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    buffer_copy(g_front_buffer, g_back_buffer);
    pal_copy(g_pal_target, save);
    pal_mix_text(g_fade_steps * 10 / 15, 0);
    g_pal_shown = 3;
    present_all(0);
}

extern int ctx_text_show_b_0,ctx_text_show_b_1,ctx_text_show_b_2,ctx_text_show_b_3,ctx_text_show_b_4,ctx_text_show_b_5,ctx_text_show_b_6,ctx_text_show_b_7,ctx_text_show_b_8,ctx_text_show_b_9,ctx_text_show_b_10,ctx_text_show_b_11,ctx_text_show_b_12,ctx_text_show_b_13,ctx_text_show_b_14,ctx_text_show_b_15,ctx_text_show_b_16,ctx_text_show_b_17,ctx_text_show_b_18,ctx_text_show_b_19,ctx_text_show_b_20,ctx_text_show_b_21;
// ?FUNCTION 0x40CCE0
void text_show_b(short id)
{
    Pal   save[16];
    BYTE *dst, *src, *p;
    DWORD t;
    int off; short i, phase, amp, level;

    pal_copy(save, g_pal_target);
    for (i = 0; i < 4; i++) {
        g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
        g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
        g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
    }
    for (i = 4; i < 8; i++) {
        g_pal_target[i].r = 0;
        g_pal_target[i].g = 0;
        g_pal_target[i].b = 0;
    }
    for (i = 8; i < 16; i++) {
        g_pal_target[i].r = 0xFF;
        g_pal_target[i].g = 0xFF;
        g_pal_target[i].b = 0xFF;
    }
    pal_black();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    p = mem_wire(g_scn_text);
    p += ((WORD *)p)[id + 1];
    msg_overlay_init(16, 10, p, 15, 0);
    level = 0;
    phase = 0;
    amp = 128;
    while (1) {
        t = tick_now();
        if (amp > 0) {
            amp -= 2;
            for (i = 0, off = 0; i < 400; i++, off += 640)
                line_shift(dst + off, src + off, (short)(sin_deg(phase + i) * amp >> 15));
        } else {
            amp = 0;
            for (i = 0, off = 0; i < 400; i++, off += 640)
                line_shift(dst + off, src + off, 0);
        }
        phase += 2;
        if (phase >= 360)
            phase = 0;
        if (!g_ov_active) {
            if (amp == 0)
                break;
            present_all(0);
        } else {
            msg_overlay_step();
            if (g_skip == 1) {
                present_all(0);
                break;
            }
            if (level < g_fade_steps) {
                if (g_bpp <= 8) {
                    level += 3;
                    if (level >= g_fade_steps)
                        level = g_fade_steps - 1;
                } else {
                    level++;
                }
                pal_mix_text(level, 0);
                present_all(0);
            }
        }
        wait_since(t, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    buffer_copy(g_front_buffer, g_back_buffer);
    pal_copy(g_pal_target, save);
    pal_mix_text(g_fade_steps * 10 / 15, 0);
    g_pal_shown = 3;
    present_all(0);
}

extern int ctx_text_show_a_0,ctx_text_show_a_1,ctx_text_show_a_2,ctx_text_show_a_3,ctx_text_show_a_4,ctx_text_show_a_5,ctx_text_show_a_6,ctx_text_show_a_7,ctx_text_show_a_8,ctx_text_show_a_9,ctx_text_show_a_10,ctx_text_show_a_11,ctx_text_show_a_12,ctx_text_show_a_13,ctx_text_show_a_14,ctx_text_show_a_15,ctx_text_show_a_16,ctx_text_show_a_17,ctx_text_show_a_18,ctx_text_show_a_19;
// ?FUNCTION 0x40CA60
void text_show_a(short id)
{
    Pal   save[16];
    BYTE *dst, *src, *p;
    DWORD t;
    int   off;
    short amp, level, phase, i, n;

    pal_copy(save, g_pal_target);
    for (i = 0; i < 4; i++) {
        g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
        g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
        g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
    }
    for (i = 4; i < 8; i++) {
        g_pal_target[i].r = 0;
        g_pal_target[i].g = 0;
        g_pal_target[i].b = 0;
    }
    for (i = 8; i < 16; i++) {
        g_pal_target[i].r = 0xFF;
        g_pal_target[i].g = 0xFF;
        g_pal_target[i].b = 0xFF;
    }
    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    p = mem_wire(g_scn_text);
    p += ((WORD *)p)[id + 1];
    msg_overlay_init(16, 10, p, 15, 0);
    level = g_fade_steps;
    g_rand_used = 1;
    amp = 0;
    phase = 0;
    while (1) {
        t = tick_now();
        if (amp < 128)
            amp++;
        else
            amp = 128;
        off = 0;
        for (i = 0; i < 400; i++) {
            n = sin_deg(phase + i) * amp >> 15;
            line_shift(dst + off, src + off, n);
            off += 640;
        }
        phase += 2;
        if (phase >= 360)
            phase = 0;
        if (!g_ov_active) {
            if (g_skip == 1)
                break;
            if (level == 0)
                break;
            if (g_bpp <= 8) {
                level -= 3;
                if (level < 0)
                    level = 0;
                pal_mix(level, 0);
            } else {
                level--;
                pal_mix(level, 0);
            }
        } else {
            msg_overlay_step();
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    pal_black();
    bg_load(0);
    screen_clear_front(g_front_buffer);
    pal_dim_in();
}
