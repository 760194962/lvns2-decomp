/* Messages over a waving picture: how it comes in (a) and goes out (b) are separate arguments */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x41A4E0 g_bpp
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41A578 g_ov_active
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41D75C g_pal_shown
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41756C g_wave2_phase
// SYMBOL 0x417570 g_wave2_amp
// SYMBOL 0x417574 g_wave_phase
// SYMBOL 0x417578 g_wave_amp

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal     g_pal_target[16];
extern WORD    g_fade_steps, g_bpp, g_low;
extern BYTE    g_ov_active, g_pal_shown;
extern HGLOBAL g_scn_text;
extern short   g_wave_phase, g_wave_amp, g_wave2_phase, g_wave2_amp;

void  pal_copy(Pal *dst, Pal *src);
void  pal_apply(void), pal_black(void), pal_dim_in(short n);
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
void  bg_load(BYTE no), screen_clear_front(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src), buffer_mask(HGLOBAL h);

// FUNCTION 0x405910
void text_show_b(short id, WORD in, WORD out)
{
    Pal   save[16];
    BYTE *src;
    DWORD t;
    BYTE *dst;
    int   off;
    int   y;
    short slow;
    short i;
    short shown;
    short state;
    short level;
    BYTE *p;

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
    if (in != 1)
        pal_apply();
    else
        pal_black();
    slow = g_low == 0;
    if (g_bpp > 8)
        slow = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    p = mem_wire(g_scn_text);
    p += ((WORD *)p)[id + 1];
    msg_overlay_init(16, 10, p, 15, 0);
    state = in == 0;
    if (in == 1)
        level = 0;
    else
        level = g_fade_steps;
    if (in == 2)
        g_wave2_phase = g_wave2_amp = 0;
    else
        g_wave2_amp = 128;
    while (1) {
        t = tick_now();
        shown = 0;
        for (i = 0, off = 0; i < 400; i++, off += 640) {
            y = i + (short)(sin_deg(g_wave2_phase + i * 2) * g_wave2_amp / 0x40000);
            if (y >= 0 && y < 400) {
                y *= 640;
                __asm {
                    pushfd
                    pushad
                    cld
                    mov ecx, 160
                    mov edi, dst
                    add edi, off
                    mov esi, src
                    add esi, y
                L1:
                    mov eax, [edi]
                    and eax, 0x0C0C0C0C
                    or eax, [esi]
                    stosd
                    add esi, 4
                    loop L1
                    popad
                    popfd
                }
            } else {
                __asm {
                    pushfd
                    pushad
                    cld
                    mov ecx, 160
                    mov edi, dst
                    add edi, off
                    mov eax, 0x0C0C0C0C
                L2:
                    and [edi], eax
                    add edi, 4
                    loop L2
                    popad
                    popfd
                }
            }
        }
        g_wave2_phase += 3;
        if (g_wave2_phase >= 360)
            g_wave2_phase -= 360;
        if (state == 0) {
            if (in == 1) {
                if (level < g_fade_steps) {
                    if (g_bpp <= 8) {
                        level += 3;
                        if (level >= g_fade_steps)
                            level = g_fade_steps;
                    } else {
                        level++;
                    }
                    pal_mix_text(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                } else {
                    state = 1;
                }
            } else if (in == 2) {
                if (g_wave2_amp < 128) {
                    if (slow)
                        g_wave2_amp++;
                    else
                        g_wave2_amp += 8;
                } else {
                    g_wave2_amp = 128;
                    state = 1;
                }
            } else {
                state = 1;
            }
        } else if (!g_ov_active && state == 1) {
            state = 2;
        } else if (state == 2) {
            if (out == 1) {
                if (level == 0)
                    break;
                if (g_bpp <= 8) {
                    level -= 3;
                    if (level < 0)
                        level = 0;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                } else {
                    level--;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                }
            } else if (out == 2) {
                if (g_wave2_amp > 0) {
                    if (slow)
                        g_wave2_amp -= 2;
                    else
                        g_wave2_amp -= 16;
                } else {
                    g_wave2_amp = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (!g_ov_active) {
            if (g_skip == 1)
                break;
        } else {
            msg_overlay_step();
        }
        if (!shown)
            present_all(0);
        wait_since(t, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (out == 0) {
        pal_copy(g_pal_target, save);
        buffer_mask(g_front_buffer);
        g_pal_shown = 3;
        present_all(0);
    } else if (out == 1) {
        pal_copy(g_pal_target, save);
        pal_black();
        bg_load(0);
        screen_clear_front(g_front_buffer);
        pal_dim_in(1);
    } else if (out == 2) {
        buffer_copy(g_front_buffer, g_back_buffer);
        pal_copy(g_pal_target, save);
        pal_mix_text(g_fade_steps * 10 / 15, 0);
        g_pal_shown = 3;
        present_all(0);
    }
}

// FUNCTION 0x405E60
void text_show_a(short id, WORD in, WORD out)
{
    Pal save[16];
    BYTE *dst;
    BYTE *src;
    BYTE *p;
    DWORD t;
    short state;
    short slow;
    short i;
    short n;
    short shown;
    int off;
    short level;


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
    if (in != 1)
        pal_apply();
    else
        pal_black();
    slow = g_low == 0;
    if (g_bpp > 8)
        slow = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    p = mem_wire(g_scn_text);
    p += ((WORD *)p)[id + 1];
    msg_overlay_init(16, 10, p, 15, 0);
    state = in == 0;
    if (in == 1)
        level = 0;
    else
        level = g_fade_steps;
    if (in == 2)
        g_wave_phase = g_wave_amp = 0;
    else
        g_wave_amp = 128;
    while (1) {
        t = tick_now();
        shown = 0;
        off = 0;
        for (i = 0; i < 400; i++) {
            line_shift(dst + off, src + off, (short)(sin_deg(g_wave_phase + i) * g_wave_amp >> 15));
            off += 640;
        }
        g_wave_phase += 2;
        if (g_wave_phase >= 360)
            g_wave_phase -= 360;
        if (state == 0) {
            if (in == 1) {
                if (level < g_fade_steps) {
                    if (g_bpp <= 8) {
                        level += 3;
                        if (level >= g_fade_steps)
                            level = g_fade_steps;
                    } else {
                        level++;
                    }
                    pal_mix_text(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                } else {
                    state = 1;
                }
            } else if (in == 2) {
                if (g_wave_amp < 128) {
                    if (slow)
                        g_wave_amp++;
                    else
                        g_wave_amp += 8;
                } else {
                    g_wave_amp = 128;
                    state = 1;
                }
            } else {
                state = 1;
            }
        } else if (!g_ov_active && state == 1) {
            state = 2;
        } else if (state == 2) {
            if (out == 1) {
                if (level == 0)
                    break;
                if (g_bpp <= 8) {
                    level -= 3;
                    if (level < 0)
                        level = 0;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                } else {
                    level--;
                    pal_mix(level, 0);
                    if (g_bpp > 8)
                        shown = 1;
                }
            } else if (out == 2) {
                if (g_wave_amp > 0) {
                    if (slow)
                        g_wave_amp -= 2;
                    else
                        g_wave_amp -= 16;
                } else {
                    g_wave_amp = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (!g_ov_active) {
            if (g_skip == 1)
                break;
        } else {
            msg_overlay_step();
        }
        if (!shown)
            present_all(0);
        wait_since(t, 1);
    }
    mem_unwire(g_scn_text);
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
    if (out == 0) {
        pal_copy(g_pal_target, save);
        buffer_mask(g_front_buffer);
        g_pal_shown = 3;
        present_all(0);
    } else if (out == 1) {
        pal_copy(g_pal_target, save);
        pal_black();
        bg_load(0);
        screen_clear_front(g_front_buffer);
        pal_dim_in(1);
    } else if (out == 2) {
        buffer_copy(g_front_buffer, g_back_buffer);
        pal_copy(g_pal_target, save);
        pal_mix_text(g_fade_steps * 10 / 15, 0);
        g_pal_shown = 3;
        present_all(0);
    }
}
