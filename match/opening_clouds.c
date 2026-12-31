/* Opening: clouds over a black title, two pairs of sliding pictures, then the title screen */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D770 g_pal_now
// SYMBOL 0x41A4E2 g_fade_steps
// SYMBOL 0x41A4E0 g_bpp
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41D75C g_pal_shown
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x4174D0 g_op_pal1
// SYMBOL 0x417500 g_op_pal2
// SYMBOL 0x407B80 lzss_decode_alloc

typedef struct { BYTE r, g, b, f; } Pal;



#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }


extern Pal    g_pal_target[16], g_pal_now[32];
extern WORD   g_fade_steps, g_bpp, g_low, g_cd_thread;
extern BYTE   g_pal_shown;
extern HANDLE g_cd_sem;
extern BYTE   g_op_pal1[16][3], g_op_pal2[16][3];
void    input_clear(void);
void    pal_apply(void), pal_black(void), pal_dim(void);
void    pal_mix(short a, short b);
DWORD   tick_now(void);
void    wait_ticks(short n), wait_confirm(void);
short   wait_since_key(DWORD t, short n);
void    present_all(RECT *r);
void    screen_clear_front(HGLOBAL h), buffer_clear(HGLOBAL h), buffer_copy(HGLOBAL dst, HGLOBAL src);
void    trans_cut(void), trans_a(void), trans_a_half(BYTE n);
void    cd_play_once(BYTE n);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
void    lfg_draw(HGLOBAL dst, HGLOBAL src, int x, int y);
void    slide_in(BYTE *dst, BYTE *src, int left, int n);
void    overlay_or(BYTE *dst, BYTE *src, int y);
short   opening_clouds(short title);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7;
// FUNCTION 0x404EA0
short opening_clouds(short title)
{
    BYTE *src;
    int off;
    DWORD t;
    HGLOBAL h2;
    DWORD size;
    BYTE *p;
    HGLOBAL h;
    short slow;
    short hold;
    short skip;
    short x;
    short k;
    short i;
    short step;
    int n;
    short hi;
    int lo;


    skip = 0;
    hold = 0;
    slow = g_low == 0;
    if (g_bpp > 8)
        slow = 0;
    screen_clear_front(g_front_buffer);
    h = pak_load("OP2_MN_W.LFG", &size);
    lfg_draw(g_front_buffer, h, 0, 0);
    handle_free(&h);
    for (x = 4; x < 16; x++) {
        if (x & 3) {
            for (i = 0; i < 3; i++) {
                g_pal_target[x].r = (g_pal_target[(short)(x / 4)].r + g_pal_target[x & 12].r) / 2;
                g_pal_target[x].g = (g_pal_target[(short)(x / 4)].g + g_pal_target[x & 12].g) / 2;
                g_pal_target[x].b = (g_pal_target[(short)(x / 4)].b + g_pal_target[x & 12].b) / 2;
            }
        }
    }
    for (i = 16; i < 32; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    p = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov edi, p
        mov ecx, 256000
    L1:
        mov al, [edi]
        cmp al, 0x0F
        jne L2
        mov al, 0x10
        mov [edi], al
    L2:
        inc edi
        loop L1
        popad
        popfd
    }
    mem_unlock(g_front_buffer);
    h2 = pak_load("OP2_KM_W.SDT", &size);
    p = mem_lock(h2);
    h = lzss_decode_alloc(p, "OP2 KUMO");
    mem_unlock(h2);
    handle_free(&h2);
    buffer_copy(g_back_buffer, g_front_buffer);
    k = 0;
    p = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = mem_lock(h);
    for (x = 0; x <= 640; x += step) {
        t = tick_now();
        off = x;
        __asm {
            pushfd
            pushad
            cld
            mov edi, p
            mov esi, src
            add esi, off
            mov ebx, 400
        L3:
            mov ecx, 160
        L4:
            mov eax, [edi]
            cmp eax, 0x10101010
            je L5
            and eax, 0x1C1C1C1C
            or eax, [esi]
            mov [edi], eax
        L5:
            add esi, 4
            add edi, 4
            loop L4
            add esi, 640
            dec ebx
            jnz L3
            popad
            popfd
        }
        if (skip == 1) {
            mem_unlock(g_back_buffer);
            break;
        }
        step = slow == 0 ? 4 : 2;
        if (wait_since_key(t, step)) {
            p = (BYTE *)mem_lock(g_back_buffer) + 0x428;
            skip = 1;
            x = 640 - step;
        } else {
            present_all(0);
            if (title == 0) {
                if (hold == 0) {
                    if (k < g_fade_steps)
                        pal_mix(k++, 0);
                    else
                        hold = 1;
                } else if (hold < 16) {
                    hold++;
                } else if (k > 0) {
                    pal_mix(k--, 0);
                } else {
                    break;
                }
            } else if (k < g_fade_steps) {
                pal_mix(k, 0);
                k++;
            }
        }
    }
    mem_unlock(g_front_buffer);
    handle_free(&h);
    if (title) {
        if (skip == 1) {
            while (k < g_fade_steps) {
                pal_mix(k, 0);
                wait_ticks(1);
                k++;
            }
            trans_a();
        }
        buffer_clear(g_back_buffer);
        h = pak_load("OP2_BACK.LFG", &size);
        lfg_draw(g_back_buffer, h, 0, 0);
        handle_free(&h);
        p = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        __asm {
            pushfd
            pushad
            cld
            mov edi, p
            mov ecx, 256000
        L6:
            mov al, [edi]
            and al, 0x10
            je L7
            mov al, 0x10
            mov [edi], al
        L7:
            inc edi
            loop L6
            popad
            popfd
        }
        mem_unlock(g_front_buffer);
        present_all(0);
        p = (BYTE *)mem_lock(g_back_buffer) + 0x428;
        for (n = 0; n < 256000; n++)
            *p++ |= 0x10;
        mem_unlock(g_back_buffer);
        for (i = 0; i < 16; i++) {
            g_pal_now[i + 16].r = g_pal_target[i].r;
            g_pal_now[i + 16].g = g_pal_target[i].g;
            g_pal_now[i + 16].b = g_pal_target[i].b;
            g_pal_now[i + 16].f = g_pal_target[i].f = 1;
            g_pal_target[i].r = g_pal_now[i].r;
            g_pal_target[i].g = g_pal_now[i].g;
            g_pal_target[i].b = g_pal_now[i].b;
            g_pal_target[i].f = g_pal_now[i].f = 1;
        }
        pal_apply();
        trans_cut();
        for (i = 0; i < 16; i++) {
            g_pal_target[i].r = g_pal_now[i + 16].r;
            g_pal_target[i].g = g_pal_now[i + 16].g;
            g_pal_target[i].b = g_pal_now[i + 16].b;
            g_pal_target[i].f = g_pal_now[i + 16].f = 1;
        }
        pal_apply();
        p = (BYTE *)mem_lock(g_back_buffer) + 0x428;
        for (n = 0; n < 256000; n++)
            *p++ &= 0x0F;
        mem_unlock(g_back_buffer);
        trans_cut();
        h = pak_load("TITLE.LFG", &size);
        lfg_draw(g_back_buffer, h, 0, 0);
        handle_free(&h);
        h = pak_load("TITLE2.LFG", &size);
        lfg_draw(g_back_buffer, h, 0, 0);
        handle_free(&h);
        trans_a_half(2);
        wait_confirm();
        h = pak_load("TITLE2_.LFG", &size);
        lfg_draw(g_back_buffer, h, 0, 0);
        handle_free(&h);
        trans_a_half(2);
        pal_dim();
        return 0;
    }
    if (k > 0) {
        do {
            k--;
            pal_mix(k, 0);
            wait_ticks(1);
        } while (k != 0);
    }
    screen_clear_front(g_front_buffer);
    return skip;
}
