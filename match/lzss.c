/* LZSS decompression. Shared with To Heart (LVNS3) */
#include "match.h"

// SYMBOL 0x41A39C g_lz_dst
// SYMBOL 0x41A380 g_lz_left
// SYMBOL 0x41A3A0 g_lz_ring_pos
// SYMBOL 0x41A388 g_lz_src

HGLOBAL mem_alloc(DWORD size, char *tag);
void    str_format(char *out, char *fmt, ...);
void    game_exit(char *msg);
extern int g_lz_left;
extern BYTE g_lz_ring[];
extern BYTE *g_lz_src;
extern int g_lz_ring_pos;
extern BYTE *g_lz_dst;
#define RING_SIZE  (4096 + 17)
#define ERR_UNPACK "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : \223W\212J\203o\203b\203t\203@"  /* メモリ不足です : 展開バッファ */

// FUNCTION 0x407AA0
int lzss_decode(BYTE *dst, BYTE *src)
{
    g_lz_dst = dst;
    g_lz_src = src;
    g_lz_left = *(int *)g_lz_src;
    g_lz_src += 4;
    if (g_lz_left <= 0)
        return 0;
    g_lz_ring_pos = 4096 - 18;
    memset(g_lz_ring, 0, RING_SIZE);
    __asm {
        pushfd
        pushad
        push ebp
        cld
        mov edi, g_lz_dst
        mov esi, g_lz_src
        mov edx, g_lz_left
        mov ebp, g_lz_ring_pos
    group:
        lodsb
        mov ah, 0FFh
        xchg al, ah
        mov cx, ax
    bit:
        shl cx, 1
        jc copy
        lodsb
        not al
        mov g_lz_ring[ebp], al
        inc ebp
        and ebp, 0FFFh
        stosb
        dec edx
        jz done
        jmp next
    copy:
        lodsw
        not ax
        movzx ebx, ax
        shr ebx, 4
        and al, 0Fh
        add al, 3
    again:
        push eax
        mov al, g_lz_ring[ebx]
        mov g_lz_ring[ebp], al
        inc ebx
        inc ebp
        and ebx, 0FFFh
        and ebp, 0FFFh
        stosb
        dec edx
        jz donea
        pop eax
        dec al
        jnz again
    next:
        or cl, cl
        jnz bit
        cmp edx, 0
        jg group
        jmp done
    donea:
        pop eax
    done:
        pop ebp
        popad
        popfd
    }
    return 1;
}

// FUNCTION 0x407B80
HGLOBAL lzss_decode_alloc(BYTE *src, char *tag)
{
    char    buf[80];
    HGLOBAL h;
    BYTE   *p;

    h = mem_alloc(*(DWORD *)src, tag);
    if (!h) {
        str_format(buf, ERR_UNPACK);
        game_exit(buf);
        return 0;
    }
    p = (BYTE *)mem_lock(h);
    lzss_decode(p, src);
    mem_unlock(h);
    return h;
}
