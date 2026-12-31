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
void    glyph_draw(short x0, short y0, short no, WORD col, WORD shadow);

// ?FUNCTION 0x401990
void quake(void)
{
    HGLOBAL h;
    BYTE *save;
    Shift *p;
    DWORD t;
    int x;
    int y;
    int off;
    int i;

    g_lock = mem_lock(g_front_buffer);
    g_lock_bits = g_lock + 0x428;
    h = mem_alloc(0x3E800, "quake buf");
    save = mem_lock(h);
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, save
        mov esi, g_lock_bits
        rep movsd
        popad
        popfd
    }
    for (i = 0, p = g_quake; i < 7; i++, p++) {
        t = tick_now();
        x = g_quake[i].x;
        y = g_quake[i].y;
        off = y * 640 + x;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, g_lock_bits
        mov esi, save
        mov eax, off
        cmp eax, 0
        jl L1
        add esi, eax
        shr eax, 2
        sub ecx, eax
        jmp L2
    L1:
        neg eax
        add edi, eax
        shr eax, 2
        sub ecx, eax
    L2:
        rep movsd
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 400
        mov edx, x
        cmp edx, 0
        je L4
        jl L3
        add edi, 624
    L3:
        stosd
        stosd
        stosd
        stosd
        add edi, 624
        loop L3
    L4:
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 2560
        mov edx, y
        cmp edx, 0
        je L6
        jl L5
        add edi, 245760
    L5:
        rep stosd
    L6:
        popad
        popfd
    }
        present_all(0);
        wait_since(t, 4);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(h);
    mem_free(h);
}

// FUNCTION 0x4057F0
void line_shift(BYTE *dst, BYTE *src, int n)
{
    __asm {
        pushfd
        pushad
        cld
        mov edi, dst
        mov esi, src
        mov ecx, 640
        mov ebx, n
        cmp ebx, 0
        jl L21
        jg L30
        shr ecx, 1
        jae L17
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L17:
        shr ecx, 1
        jae L18
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L18:
        or ecx, ecx
        je L20
    L19:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L19
    L20:
        popad
        popfd
        jmp L39
    L21:
        neg ebx
        sub ecx, ebx
        xor eax, eax
        xchg ebx, ecx
        shr ecx, 1
        jae L22
        and byte ptr [edi], 12
        inc edi
    L22:
        shr ecx, 1
        jae L23
        and word ptr [edi], 3084
        add edi, 2
    L23:
        or ecx, ecx
        je L25
    L24:
        and dword ptr [edi], 202116108
        add edi, 4
        loop L24
    L25:
        xchg ebx, ecx
        shr ecx, 1
        jae L26
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L26:
        shr ecx, 1
        jae L27
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L27:
        or ecx, ecx
        je L29
    L28:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L28
    L29:
        popad
        popfd
        jmp L39
    L30:
        sub ecx, ebx
        add esi, ebx
        shr ecx, 1
        jae L31
        and byte ptr [edi], 12
        lodsb
        or byte ptr [edi], al
        inc edi
    L31:
        shr ecx, 1
        jae L32
        and word ptr [edi], 3084
        lodsw
        or word ptr [edi], ax
        add edi, 2
    L32:
        or ecx, ecx
        je L34
    L33:
        and dword ptr [edi], 202116108
        lodsd
        or dword ptr [edi], eax
        add edi, 4
        loop L33
    L34:
        xchg ebx, ecx
        shr ecx, 1
        jae L35
        and byte ptr [edi], 12
        inc edi
    L35:
        shr ecx, 1
        jae L36
        and word ptr [edi], 3084
        add edi, 2
    L36:
        or ecx, ecx
        je L38
    L37:
        and dword ptr [edi], 202116108
        add edi, 4
        loop L37
    L38:
        popad
        popfd
    L39:
    }
}

// FUNCTION 0x4073D0
void cursor_blink(void)
{
    short i, j;

    if (g_input_flags & 0x30) {
        g_lock = mem_lock(g_front_buffer);
        g_lock_pal = g_lock + 0x28;
        g_lock_bits = g_lock_pal + (g_view_h - g_cursor_y - 1) * g_view_w + g_cursor_x + 0x400;
        for (i = 0; i < 26; i++) {
            for (j = 0; j < 26; j++) {
                *g_lock_bits &= 3;
                g_lock_bits++;
            }
            g_lock_bits -= g_view_w + 26;
        }
        mem_unlock(g_front_buffer);
        g_cursor_shown = g_cursor_on = 0;
        input_clear();
    } else if (g_cursor_wait) {
        g_cursor_wait--;
    } else if (!g_cursor_shown) {
        glyph_draw(g_cursor_x, g_cursor_y, g_cursor_glyph, 8, 4);
        g_cursor_shown = 1;
        g_cursor_wait = 4;
    } else {
        g_lock = mem_lock(g_front_buffer);
        g_lock_pal = g_lock + 0x28;
        g_lock_bits = g_lock_pal + (g_view_h - g_cursor_y - 1) * g_view_w + g_cursor_x + 0x400;
        for (i = 0; i < 26; i++) {
            for (j = 0; j < 26; j++) {
                *g_lock_bits &= 3;
                g_lock_bits++;
            }
            g_lock_bits -= g_view_w + 26;
        }
        mem_unlock(g_front_buffer);
        g_cursor_shown = 0;
        g_cursor_wait = 4;
    }
}
