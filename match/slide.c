/* Pieces of the opening: a 336-pixel picture sliding in, a 448-pixel picture laid over the screen */
#include "match.h"

// FUNCTION 0x404640
void slide_in(BYTE *dst, BYTE *src, int left, int n)
{
    if (!left) {
        __asm {
        pushfd
        pushad
        cld
        mov esi, src
        mov edi, dst
        mov edx, 400
        xor eax, eax
        mov ebx, n
        mov ecx, 640
        sub ecx, ebx
    L1:
        push esi
        push ecx
        push ebx
        shr ecx, 1
        jnc L2
        stosb
    L2:
        shr ecx, 1
        jnc L3
        stosw
    L3:
        rep stosd
        mov ecx, ebx
        shr ecx, 1
        jnc L4
        movsb
    L4:
        shr ecx, 1
        jnc L5
        movsw
    L5:
        rep movsd
        pop ebx
        pop ecx
        pop esi
        add esi, 336
        dec edx
        jnz L1
        popad
        popfd
        }
    } else {
        __asm {
        pushfd
        pushad
        cld
        mov esi, src
        mov edi, dst
        mov edx, 400
        xor eax, eax
        mov ecx, n
        mov ebx, 640
        sub ebx, ecx
        add esi, 336
        sub esi, ecx
    L6:
        push esi
        push ecx
        push ebx
        shr ecx, 1
        jnc L7
        movsb
    L7:
        shr ecx, 1
        jnc L8
        movsw
    L8:
        rep movsd
        mov ecx, ebx
        shr ecx, 1
        jnc L9
        stosb
    L9:
        shr ecx, 1
        jnc L10
        stosw
    L10:
        rep stosd
        pop ebx
        pop ecx
        pop esi
        add esi, 336
        dec edx
        jnz L6
        popad
        popfd
        }
    }
}

// FUNCTION 0x404700
void overlay_or(BYTE *dst, BYTE *src, int y)
{
    int h;

    h = y + 352;
    if (h > 400) {
        src += (h - 400) * 448;
        h = 400;
    } else {
        dst += (400 - h) * 640;
    }
    __asm {
        pushfd
        pushad
        cld
        mov esi, src
        mov edi, dst
        mov edx, h
    L1:
        push edi
        mov ecx, 112
    L2:
        mov eax, [esi]
        or [edi], eax
        add esi, 4
        add edi, 4
        loop L2
        pop edi
        add edi, 640
        dec edx
        jnz L1
        popad
        popfd
    }
}

// FUNCTION 0x406360
void buffer_mask(HGLOBAL h)
{
    BYTE *p;

    p = (BYTE *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, p
        mov eax, 0x03030303
    L1:
        and [edi], eax
        add edi, 4
        loop L1
        popad
        popfd
    }
    mem_unlock(h);
}
