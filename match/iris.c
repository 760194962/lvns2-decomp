/* A growing or shrinking circle (kind 13) */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D6F0 g_pal_chr
// SYMBOL 0x41D920 g_pal_41D920
// SYMBOL 0x41D770 g_pal_now
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x4132D0 pal_apply
// SYMBOL 0x413320 pal_black
// SYMBOL 0x40D420 pal_copy
// SYMBOL 0x40D9F0 tick_now
// SYMBOL 0x40DA00 wait_since
// SYMBOL 0x40DB70 present_all
// SYMBOL 0x40D620 buffer_clear
// SYMBOL 0x40D670 buffer_copy
// SYMBOL 0x40D520 rect_fill
// SYMBOL 0x40A330 sin_half
// SYMBOL 0x40A390 cos_half

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal  g_pal_target[16], g_pal_chr[16], g_pal_41D920[16], g_pal_now[32];
extern WORD g_fade_steps;

void  pal_apply(void);
void  pal_black(void);
void  pal_copy(Pal *d, Pal *s);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  present_all(RECT *r);
void  buffer_clear(HGLOBAL h);
void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  screen_clear_front(HGLOBAL h);
void  rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col);
WORD  random_byte(int lo);
void  trans_cut(void);
short sin_half(short a);
short cos_half(short a);

extern int ctx_in_13_0,ctx_in_13_1,ctx_in_13_2,ctx_in_13_3;
// FUNCTION 0x403D30
void in_13(void)
{
    BYTE *dst;
    short i, r, a;
    DWORD x0, y0, x1, y1, t, k;
    int   w, h, off;

    pal_black();
    trans_cut();
    for (i = 16; i < 32; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov ecx, 64000
                mov eax, 0x10101010
            L1:
                or [edi], eax
                add edi, 4
                loop L1
                popad
                popfd
            }
    present_all(0);
    pal_apply();
    for (r = 1; r < 64; r += 2) {
        t = tick_now();
        k = r * 6;
        x0 = sin_half(0) * k / 32768;
        if (x0 > 320)
            x0 = 320;
        y0 = cos_half(0) * k / 32768;
        if (y0 > 200)
            y0 = 200;
        for (a = 1; a < 181; a++) {
            y1 = cos_half(a) * k / 32768;
            if (y1 > 200)
                y1 = 200;
            x1 = sin_half(a) * k / 32768;
            if (x1 > 320)
                x1 = 320;
            if (y1 == y0)
                x0 = x1;
            if (y1 < y0 || a == 180) {
                if (x1 > x0 || a == 180) {
                    if ((x0 && y0) || a == 180) {
                        off = (200 - y0) * 640 + 320 - x0;
                        w = x0 * 2;
                        h = y0 - y1;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov eax, 0x0F0F0F0F
                mov edx, h
            L21:
                push edi
                mov ecx, w
                shr ecx, 1
                jnc L22
                and [edi], al
                inc edi
            L22:
                shr ecx, 1
                jnc L23
                and [edi], ax
                add edi, 2
            L23:
                or ecx, ecx
                jz L25
            L24:
                and [edi], eax
                add edi, 4
                loop L24
            L25:
                pop edi
                add edi, 640
                dec edx
                jnz L21
                popad
                popfd
            }
                        off = (200 + y1) * 640 + 320 - x0;
                        w = x0 * 2;
                        h = y0 - y1;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov eax, 0x0F0F0F0F
                mov edx, h
            L31:
                push edi
                mov ecx, w
                shr ecx, 1
                jnc L32
                and [edi], al
                inc edi
            L32:
                shr ecx, 1
                jnc L33
                and [edi], ax
                add edi, 2
            L33:
                or ecx, ecx
                jz L35
            L34:
                and [edi], eax
                add edi, 4
                loop L34
            L35:
                pop edi
                add edi, 640
                dec edx
                jnz L31
                popad
                popfd
            }
                    }
                    x0 = x1;
                    y0 = y1;
                }
            }
        }
        wait_since(t, 1);
        present_all(0);
    }
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov ecx, 64000
                mov eax, 0x0F0F0F0F
            L4:
                and [edi], eax
                add edi, 4
                loop L4
                popad
                popfd
            }
    mem_unlock(g_front_buffer);
}

extern int ctx_out_13_0,ctx_out_13_1,ctx_out_13_2;
// FUNCTION 0x410F50
void out_13(void)
{
    DWORD t, k, x0, y0, x1, y1;
    short r, a, i, first;

    trans_cut();
    present_all(0);
    for (i = 16; i < 32; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    mem_lock(g_front_buffer);
    pal_apply();
    for (r = 63; r > 0; r -= 2) {
        t = tick_now();
        k = r * 6;
        x0 = sin_half(0) * k / 32768;
        if (x0 > 320)
            x0 = 320;
        y0 = cos_half(0) * k / 32768;
        if (y0 > 200)
            y0 = 200;
        first = 1;
        for (a = 1; a < 181; a++) {
            y1 = cos_half(a) * k / 32768;
            if (y1 > 200)
                y1 = 200;
            x1 = sin_half(a) * k / 32768;
            if (x1 > 320)
                x1 = 320;
            if (y1 == y0)
                x0 = x1;
            if (y1 < y0 || a == 180) {
                if (x1 > x0 || a == 180) {
                    if ((x0 && y0) || a == 180) {
                        if (first == 1) {
                            first = 0;
                            if (y0 < 200) {
                            rect_fill(g_front_buffer, 0, 0, 639, 199 - y0, 16);
                            rect_fill(g_front_buffer, 0, 200 + y0, 639, 399, 16);
                            }
                        }
                        if (x0 < 320) {
                            rect_fill(g_front_buffer, 0, 200 - y0, 319 - x0, 199 - y1, 16);
                            rect_fill(g_front_buffer, 0, 200 + y1, 319 - x0, 199 + y0, 16);
                            rect_fill(g_front_buffer, 320 + x0, 200 - y0, 639, 199 - y1, 16);
                            rect_fill(g_front_buffer, 320 + x0, 200 + y1, 639, 199 + y0, 16);
                        }
                    }
                    x0 = x1;
                    y0 = y1;
                }
            }
        }
        wait_since(t, 1);
        present_all(0);
    }
    mem_unlock(g_front_buffer);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}
