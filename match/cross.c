/* Cross fade: both pictures in one buffer, two bits each (kind 18) */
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

extern int ctx_in_18_0;
// FUNCTION 0x404230
void in_18(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   i, j, a, b, m, n;

    for (i = 0; i < 16; i++) {
        g_pal_target[i].r = g_pal_41D920[i & 3].r;
        g_pal_target[i].g = g_pal_41D920[i & 3].g;
        g_pal_target[i].b = g_pal_41D920[i & 3].b;
    }
    pal_apply();
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
            __asm {
                pushfd
                pushad
                cld
                mov esi, src
                mov edi, dst
                mov ecx, 64000
            L1:
                lodsd
                shl eax, 2
                or [edi], eax
                add edi, 4
                loop L1
                popad
                popfd
            }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    present_all(0);
    for (i = 0; i < g_fade_steps; i++) {
        t = tick_now();
        for (j = 0; j < 16; j++) {
            m = j & 3;
            n = j >> 2;
            a = i < g_fade_steps ? g_pal_41D920[m].r * (g_fade_steps - i) / g_fade_steps : 0;
            b = i >= 0 ? g_pal_chr[n].r * (i + 1) / g_fade_steps : 0;
            g_pal_target[j].r = b > a ? b : a;
            a = i < g_fade_steps ? g_pal_41D920[m].g * (g_fade_steps - i) / g_fade_steps : 0;
            b = i >= 0 ? g_pal_chr[n].g * (i + 1) / g_fade_steps : 0;
            g_pal_target[j].g = b > a ? b : a;
            a = i < g_fade_steps ? g_pal_41D920[m].b * (g_fade_steps - i) / g_fade_steps : 0;
            b = i >= 0 ? g_pal_chr[n].b * (i + 1) / g_fade_steps : 0;
            g_pal_target[j].b = b > a ? b : a;
        }
        wait_since(t, 2);
        pal_apply();
    }
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov ecx, 64000
            L2:
                mov eax, [edi]
                mov edx, eax
                shr eax, 2
                and eax, 0x03030303
                and edx, 0x0C0C0C0C
                or eax, edx
                stosd
                loop L2
                popad
                popfd
            }
    mem_unlock(g_front_buffer);
    present_all(0);
    for (n = 0; n < 16; n++) {
        g_pal_target[n].r = g_pal_chr[n & 3].r;
        g_pal_target[n].g = g_pal_chr[n & 3].g;
        g_pal_target[n].b = g_pal_chr[n & 3].b;
    }
    pal_apply();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pal_copy(g_pal_target, g_pal_chr);
    pal_apply();
}
