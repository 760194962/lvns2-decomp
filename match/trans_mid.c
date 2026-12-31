/* Buffer changes with the picture kept: dither and stripes, whole or half screen */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x419498 g_dither
// SYMBOL 0x41A54A g_rand_used

extern WORD g_low, g_rand_used;
extern WORD g_dither[16];

void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_grow(RECT *r, int x0, int y0, int x1, int y1);
WORD  random_byte(WORD mode);

// SYMBOL 0x419490 g_half_x2
// SYMBOL 0x4194B8 g_half_x3
// SYMBOL 0x4194C0 g_half_x4
extern WORD g_half_x2[], g_half_x3[], g_half_x4[];

void trans_cut(void);
void trans_half(BYTE n);

// FUNCTION 0x411950
void trans_lines(void)
{
    BYTE *dst, *src, *dst2, *src2;
    DWORD t;
    int   i;

    if (g_skip != 1 && g_low != 1) {
        dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
        dst2 = dst + 399 * 640;
        src2 = src + 399 * 640;
        for (i = 0; i < 200; i++) {
            t = tick_now();
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 160
        rep movsd
        mov edi, dst2
        mov esi, src2
        mov ecx, 160
        rep movsd
        popad
        popfd
    }
            dst += 1280;
            src += 1280;
            dst2 -= 1280;
            src2 -= 1280;
            rect_set(&g_dirty_rect, 0, i * 2, 640, i * 2 + 1);
            present_all(&g_dirty_rect);
            rect_set(&g_dirty_rect, 0, 399 - i * 2, 640, 400 - i * 2);
            present_all(&g_dirty_rect);
            wait_since(t, 1);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_cut();
    }
}

// FUNCTION 0x411AB0
void trans_lines_half(BYTE n)
{
    BYTE *dst, *src, *dst2, *src2;
    DWORD t;
    int   i;

    if (g_skip != 1 && g_low != 1) {
        dst = (BYTE *)mem_lock(g_front_buffer) + g_half_x2[n] + 0x428;
        src = (BYTE *)mem_lock(g_back_buffer) + g_half_x2[n] + 0x428;
        dst2 = dst + 399 * 640;
        src2 = src + 399 * 640;
        for (i = 0; i < 200; i++) {
            t = tick_now();
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 80
        rep movsd
        mov edi, dst2
        mov esi, src2
        mov ecx, 80
        rep movsd
        popad
        popfd
    }
            dst += 1280;
            src += 1280;
            dst2 -= 1280;
            src2 -= 1280;
            rect_set(&g_dirty_rect, g_half_x2[n], i * 2, g_half_x2[n] + 320, i * 2 + 1);
            present_all(&g_dirty_rect);
            rect_set(&g_dirty_rect, g_half_x2[n], 399 - i * 2, g_half_x2[n] + 320, 400 - i * 2);
            present_all(&g_dirty_rect);
            wait_since(t, 1);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_half(n);
    }
}

// FUNCTION 0x411C40
void trans_a(void)
{
    BYTE *dst, *src, *d, *s;
    DWORD t;
    WORD *p;
    WORD off;

    if (g_skip != 1 && g_low != 1) {
        dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
        for (p = g_dither; p < g_dither + 16; p++) {
            t = tick_now();
            off = *p;
            d = off + dst;
            s = &src[off];
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ebx, 100
    L1:
        mov ecx, 160
    L2:
        movsb
        add edi, 3
        add esi, 3
        loop L2
        add edi, 1920
        add esi, 1920
        dec ebx
        jne L1
        popad
        popfd
    }
            present_all(0);
            wait_since(t, 3);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_cut();
    }
}

extern int ctx_trans_a_half_0,ctx_trans_a_half_1,ctx_trans_a_half_2;
extern int ctx_trans_a_half_0,ctx_trans_a_half_1,ctx_trans_a_half_2,ctx_trans_a_half_3,ctx_trans_a_half_4,ctx_trans_a_half_5,ctx_trans_a_half_6;
// FUNCTION 0x411D40
void trans_a_half(BYTE n)
{
    BYTE *dst, *src, *d, *s;
    DWORD t;
    WORD *p;
    WORD off;
    int x;

    if (g_skip != 1 && g_low != 1) {
        dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
        for (p = g_dither; p < g_dither + 16; p++) {
            t = tick_now();
            x = g_half_x3[n];
            off = *p;
            d = x + (off + dst);
            s = (off + x) + src;
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ebx, 100
    L1:
        mov ecx, 80
    L2:
        movsb
        add edi, 3
        add esi, 3
        loop L2
        add edi, 2240
        add esi, 2240
        dec ebx
        jne L1
        popad
        popfd
    }
            rect_set(&g_dirty_rect, g_half_x3[n], 0, g_half_x3[n] + 320, 400);
            present_all(&g_dirty_rect);
            wait_since(t, 3);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_half(n);
    }
}

// FUNCTION 0x411EA0
void trans_b(void)
{
    DWORD *dst, *src, *d, *s;
    DWORD t;
    int   off;
    int   i, n, y;

    if (g_skip != 1 && g_low != 1) {
        dst = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + 0x428);
        src = (DWORD *)((BYTE *)mem_lock(g_back_buffer) + 0x428);
        for (n = 0; n < 41; n++) {
            t = tick_now();
            y = n * 16;
            off = (399 - y) * 640 / 4;
            d = dst + off;
            s = src + off;
            rect_set(&g_dirty_rect, 640, 400, 0, 0);
            for (i = 0; i < 16; i++) {
                if (y >= 0 && y < 400) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ecx, 160
        rep movsd
        popad
        popfd
    }
                    d += 17 * 160;
                    s += 17 * 160;
                    rect_grow(&g_dirty_rect, 0, y, 640, y + 1);
                } else {
                    d += 17 * 160;
                    s += 17 * 160;
                }
                y -= 17;
            }
            present_all(&g_dirty_rect);
            wait_since(t, 2);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_cut();
    }
}

// FUNCTION 0x412010
void trans_b_half(BYTE m)
{
    DWORD *dst, *src, *d, *s;
    DWORD t;
    int   off;
    int   i, n, y;

    if (g_skip != 1 && g_low != 1) {
        dst = (DWORD *)((BYTE *)mem_lock(g_front_buffer) + 0x428);
        src = (DWORD *)((BYTE *)mem_lock(g_back_buffer) + 0x428);
        for (n = 0; n < 41; n++) {
            t = tick_now();
            y = n * 16;
            off = (399 - y) * 640 / 4 + (WORD)(g_half_x4[m] >> 2);
            d = dst + off;
            s = src + off;
            rect_set(&g_dirty_rect, 640, 400, 0, 0);
            for (i = 0; i < 16; i++) {
                if (y >= 0 && y < 400) {
    __asm {
        pushfd
        pushad
        cld
        mov edi, d
        mov esi, s
        mov ecx, 80
        rep movsd
        popad
        popfd
    }
                    d += 17 * 160;
                    s += 17 * 160;
                    rect_grow(&g_dirty_rect, g_half_x4[m], y, g_half_x4[m] + 320, y + 1);
                } else {
                    d += 17 * 160;
                    s += 17 * 160;
                }
                y -= 17;
            }
            present_all(&g_dirty_rect);
            wait_since(t, 2);
        }
        mem_unlock(g_front_buffer);
        mem_unlock(g_back_buffer);
    } else {
        trans_half(m);
    }
}
