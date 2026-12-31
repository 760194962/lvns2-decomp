#include "match.h"

/* read again at every use */
extern volatile WORD g_window_w, g_window_h;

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

extern RECT g_dirty_window;
extern WORD g_view_w, g_view_h;

void rect_grow(RECT *r, int x0, int y0, int x1, int y1);

// FUNCTION 0x40D520
void rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col)
{
    BYTE *p;
    int   w, h;
    DWORD c4;

    col *= 0x101;
    c4 = col + (col << 16);
    w = x1 - x0 + 1;
    h = y1 - y0 + 1;
    p = (BYTE *)mem_lock(dib) + 0x428;
    p += (399 - y0) * 640 + x0;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov eax, c4
        mov edx, h
    L1:
        push edi
        mov ecx, w
        shr ecx, 1
        jnc L2
        stosb
    L2:
        shr ecx, 1
        jnc L3
        stosw
    L3:
        rep stosd
        pop edi
        sub edi, 640
        dec edx
        jnz L1
        popad
        popfd
    }
    mem_unlock(dib);
}

extern int ctx_rect_copy_buffer_0;
// FUNCTION 0x40D6E0
void rect_copy_buffer(HGLOBAL d, HGLOBAL s, RECT *r)
{
    int   w, h, off;
    BYTE *src, *dst;

    off = (399 - r->top) * 640 + r->left;
    w = r->right - r->left + 1;
    h = r->bottom - r->top + 1;
    dst = (BYTE *)mem_lock(d) + off + 0x428;
    src = (BYTE *)mem_lock(s) + off + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, dst
        mov esi, src
        mov edx, w
        mov eax, w
        add edx, 640
        mov ebx, h
    row:
        mov ecx, eax
        shr ecx, 1
        jnc L1
        movsb
    L1:
        shr ecx, 1
        jnc L2
        movsw
    L2:
        rep movsd
        sub edi, edx
        sub esi, edx
        dec ebx
        jnz row
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40D7A0
void rect_grab(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    BYTE *src, *dst;
    short i, j;

    dst = mem_lock(d);
    src = (BYTE *)mem_lock(s) + 0x428 + (399 - y) * 640 + x;
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        src -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
}


// FUNCTION 0x40DB70
void present_all(RECT *r)
{
    if (r == 0) {
        InvalidateRect(g_hwnd, 0, 0);
    } else {
        if (r->right <= r->left || r->bottom <= r->top)
            return;
        g_dirty_window.left = r->left * g_window_w / g_view_w;
        g_dirty_window.top = r->top * g_window_h / g_view_h;
        g_dirty_window.right = r->right * g_window_w / g_view_w + 1;
        g_dirty_window.bottom = r->bottom * g_window_h / g_view_h + 1;
        InvalidateRect(g_hwnd, &g_dirty_window, 0);
        r->left = 640;
        r->top = 400;
        r->right = 0;
        r->bottom = 0;
    }
    UpdateWindow(g_hwnd);
}
