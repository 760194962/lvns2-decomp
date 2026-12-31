/* Screen shake, glyphs, the waiting cursor and shifted picture lines */
#include "match.h"

// ?SYMBOL 0x413030 g_quake
// SYMBOL 0x41D740 g_lock
// SYMBOL 0x41DA38 g_lock_bits
// SYMBOL 0x41DA40 g_lock_pal
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x41EB82 g_cursor_shown
// SYMBOL 0x41EB8A g_cursor_on
// SYMBOL 0x41EB8E g_cursor_glyph
// SYMBOL 0x41EB90 g_cursor_wait
// SYMBOL 0x41EB96 g_cursor_x
// SYMBOL 0x41EB98 g_cursor_y

typedef struct { short x, y; } Shift;

extern Shift   g_quake[7];
extern BYTE   *g_lock, *g_lock_bits, *g_lock_pal;
extern HGLOBAL g_knj;
extern WORD    g_view_w, g_view_h;
extern BYTE    g_input_flags;
extern WORD    g_cursor_shown, g_cursor_on, g_cursor_glyph, g_cursor_wait, g_cursor_x, g_cursor_y;
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n);
void    present_all(RECT *r);
void    rect_grow(RECT *r, int x0, int y0, int x1, int y1);
void    input_clear(void);

extern int ctx_glyph_draw_0,ctx_glyph_draw_1,ctx_glyph_draw_2,ctx_glyph_draw_3,ctx_glyph_draw_4,ctx_glyph_draw_5,ctx_glyph_draw_6,ctx_glyph_draw_7,ctx_glyph_draw_8,ctx_glyph_draw_9;
// FUNCTION 0x4029A0
void glyph_draw(short x0, short y0, short no, WORD col, WORD shadow)
{
    BYTE *src;
    BYTE *dst;
    int x;
    int y;

    if (no == 0) {
        rect_grow(&g_dirty_rect, x0, y0, x0 + 26, y0 + 26);
        return;
    }
    no--;
    src = mem_lock(g_knj);
    g_lock = mem_lock(g_front_buffer);
    g_lock_pal = g_lock + 0x28;
    g_lock_bits = g_lock_pal + 0x400;
    src += no * 72;
    y = y0;
    x = x0;
    dst = x + (g_view_h - y - 1) * g_view_w + g_lock_bits;
    __asm {
        pushfd
        pushad
        cld
        mov ax, col
        mov dl, al
        mov ax, shadow
        mov dh, al
        mov edi, dst
        mov esi, src
        mov ebx, 3
    L7:
        mov ecx, 24
    L8:
        lodsb
        shl al, 1
        jae L9
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L9:
        inc edi
        shl al, 1
        jae L10
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L10:
        inc edi
        shl al, 1
        jae L11
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L11:
        inc edi
        shl al, 1
        jae L12
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L12:
        inc edi
        shl al, 1
        jae L13
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L13:
        inc edi
        shl al, 1
        jae L14
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L14:
        inc edi
        shl al, 1
        jae L15
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L15:
        inc edi
        shl al, 1
        jae L16
        mov byte ptr [edi - 1278], dh
        mov byte ptr [edi], dl
    L16:
        sub edi, 647
        dec ecx
        jne L8
        add edi, 15368
        dec ebx
        jne L7
        popad
        popfd
    }
    rect_grow(&g_dirty_rect, x, y, x + 26, y + 26);
    mem_unlock(g_front_buffer);
    mem_unlock(g_knj);
}
