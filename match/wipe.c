/* Wipes from the four sides (kinds 14 to 17) */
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

// FUNCTION 0x403FF0
void in_wipe(short n)
{
    BYTE *dst, *src;
    DWORD t, w;
    int   i, off;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    switch (n) {
    case 0:
        for (i = 1; i <= 25; i++) {
            t = tick_now();
            w = i * 10240;
            off = 256000 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov ecx, w
                rep movsd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 1:
        for (i = 1; i <= 40; i++) {
            t = tick_now();
            w = i * 16;
            off = 640 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov edx, 400
                mov ebx, w
            L1:
                push edi
                push esi
                mov ecx, ebx
                rep movsd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz L1
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 2:
        for (i = 1; i <= 25; i++) {
            t = tick_now();
            w = i * 10240;
            off = 256000 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add edi, off
                mov ecx, w
                rep movsd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 3:
        for (i = 1; i <= 40; i++) {
            t = tick_now();
            w = i * 16;
            off = 640 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                mov edx, 400
                mov ebx, w
            L2:
                push edi
                push esi
                mov ecx, ebx
                rep movsd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz L2
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
}

// FUNCTION 0x411240
void out_wipe(short n)
{
    BYTE *dst, *src;
    DWORD t, w;
    int   i, off;

    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    switch (n) {
    case 0:
        for (i = 0; i < 24; i++) {
            t = tick_now();
            w = (24 - i) * 10240;
            off = 245760 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                mov ecx, 2560
                mov eax, 0x10101010
                rep stosd
                mov ecx, w
                rep movsd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 1:
        for (i = 0; i < 39; i++) {
            t = tick_now();
            w = (39 - i) * 16;
            off = 624 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                add edi, off
                mov esi, src
                mov edx, 400
                mov ebx, w
                mov eax, 0x10101010
            L3:
                push edi
                push esi
                stosd
                stosd
                stosd
                stosd
                mov ecx, ebx
                rep movsd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz L3
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 2:
        for (i = 0; i < 24; i++) {
            t = tick_now();
            w = (24 - i) * 10240;
            off = 256000 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov ecx, w
                rep movsd
                mov ecx, 2560
                mov eax, 0x10101010
                rep stosd
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    case 3:
        for (i = 0; i < 39; i++) {
            t = tick_now();
            w = (39 - i) * 16;
            off = 640 - w;
            w /= 4;
            __asm {
                pushfd
                pushad
                cld
                mov edi, dst
                mov esi, src
                add esi, off
                mov edx, 400
                mov ebx, w
                mov eax, 0x10101010
            L4:
                push edi
                push esi
                mov ecx, ebx
                rep movsd
                stosd
                stosd
                stosd
                stosd
                pop esi
                pop edi
                add esi, 640
                add edi, 640
                dec edx
                jnz L4
                popad
                popfd
            }
            wait_since(t, 1);
            present_all(0);
        }
        break;
    }
    mem_unlock(g_back_buffer);
    mem_unlock(g_front_buffer);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}
