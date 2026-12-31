#include "match.h"

// SYMBOL 0x406600 mem_lock
// SYMBOL 0x406620 mem_unlock
// SYMBOL 0x40D480 rect_grow
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x41D970 g_dirty_window
// SYMBOL 0x41DA30 g_window_w
// SYMBOL 0x41DA32 g_window_h
// SYMBOL 0x41DA3C g_view_w
// SYMBOL 0x41DA3E g_view_h
// SYMBOL 0x41D734 g_hwnd




extern WORD g_window_w, g_window_h, g_view_w, g_view_h;
void rect_grow(RECT *r, int x0, int y0, int x1, int y1);
extern RECT g_dirty_window;

extern int p_0,p_1,p_2,p_3;
// FUNCTION 0x40D880
void rect_put(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    short i;
    BYTE *dst;
    extern int q_2,q_1;
    short j;
    BYTE *src;


    dst = (BYTE *)mem_lock(d) + 0x428 + (399 - y) * 640 + x;
    src = mem_lock(s);
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        dst -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
    rect_grow(&g_dirty_rect, x, y, x + w, y + h);
}
