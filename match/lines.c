/* Lines in random order (kind 19) */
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

// FUNCTION 0x404510
void in_19(void)
{
    BYTE  done[400];
    BYTE *dst, *src;
    DWORD t;
    int   n, y, r, k, off;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    memset(done, 0, 400);
    for (n = 0; n < 25; n++) {
        t = tick_now();
        for (y = 0; y < 400; y += 25) {
            r = random_byte(2) * 25 / 256;
            for (;;) {
                k = y + r;
                if (!done[k])
                    break;
                r = (r + 1) % 25;
            }
            done[k] = 1;
            if (k >= 0 && k < 400) {
                off = k * 640;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                add esi, off
                mov ecx, 160
                rep movsd
                popad
                popfd
            }
            }
        }
        present_all(0);
        wait_since(t, 2);
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

// FUNCTION 0x4114F0
void out_19(void)
{
    BYTE  done[400];
    BYTE *dst;
    DWORD t;
    int   n, y, r, k, off;

    memset(done, 0, 400);
    buffer_clear(g_back_buffer);
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (n = 0; n < 25; n++) {
        t = tick_now();
        for (y = 0; y < 400; y += 25) {
            r = random_byte(2) * 25 / 256;
            for (;;) {
                k = y + r;
                if (!done[k])
                    break;
                r = (r + 1) % 25;
            }
            done[k] = 1;
            if (k >= 0 && k < 400) {
                off = k * 640;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov ecx, 160
                xor eax, eax
                rep stosd
                popad
                popfd
            }
            }
        }
        present_all(0);
        wait_since(t, 2);
    }
    mem_unlock(g_front_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}
