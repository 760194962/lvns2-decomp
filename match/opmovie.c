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

#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }

// FUNCTION 0x404780
short opening_movie(void)
{
    BYTE *dst;
    BYTE *over;
    BYTE *p;
    DWORD t;
    BYTE *pa;
    BYTE *pb;
    DWORD size;
    short x;
    HGLOBAL ha;
    HGLOBAL h;
    short skip;
    short slow;
    short step;
    short i;
    HGLOBAL hb;
    short k;


    input_clear();
    hb = 0;
    ha = 0;
    h = 0;
    slow = g_low == 0;
    if (g_bpp > 8)
        slow = 0;
    pal_black();
    t = tick_now();
    CD(cd_play_once(1));
    if (wait_since_key(t, 30))
        return 0;
    input_clear();
    skip = opening_clouds(0);
    if (!skip) {
        h = pak_load("OP1W.SDT", &size);
        p = mem_lock(h);
        ha = lzss_decode_alloc(p, "OP1A BUF");
        mem_unlock(h);
        handle_free(&h);
        h = pak_load("OP2W.SDT", &size);
        p = mem_lock(h);
        hb = lzss_decode_alloc(p, "OP1B BUF");
        mem_unlock(h);
        handle_free(&h);
        for (i = 0; i < 16; i++) {
            g_pal_target[i].r = (g_op_pal1[i][0] << 8) / 15;
            g_pal_target[i].g = (g_op_pal1[i][1] << 8) / 15;
            g_pal_target[i].b = (g_op_pal1[i][2] << 8) / 15;
        }
    }
    k = 0;
    if (!skip) {
        screen_clear_front(g_front_buffer);
        pa = mem_lock(ha);
        pb = mem_lock(hb);
        dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        i = 0;
        step = slow ? 2 : 4;
        do {
            t = tick_now();
            if (slow) {
                if (i < 64 && (i & 3) == 0 && k < 15) {
                    k++;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
                if (i >= 96 && (i & 3) == 0 && k > 0) {
                    k--;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
            } else {
                if (i < 64 && k < 15) {
                    k++;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
                if (i >= 96 && k > 0) {
                    k--;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
            }
            slide_in(dst, pa, 0, i + 176);
            overlay_or(dst, pb, i);
            if (wait_since_key(t, step)) {
                skip = 1;
                break;
            }
            present_all(0);
            i += step;
        } while (i < 160);
        mem_unlock(g_front_buffer);
        mem_unlock(hb);
        mem_unlock(ha);
        g_pal_shown = 1;
        for (; k >= 0; k--) {
            pal_mix(k * g_fade_steps / 15, 0);
            wait_ticks(2);
        }
        pal_black();
        screen_clear_front(g_front_buffer);
    }
    handle_free(&ha);
    handle_free(&hb);
    if (!skip)
        skip = opening_clouds(0);
    if (!skip) {
        h = pak_load("OP3W.SDT", &size);
        p = mem_lock(h);
        ha = lzss_decode_alloc(p, "OP1C BUF");
        mem_unlock(h);
        handle_free(&h);
        h = pak_load("OP4W.SDT", &size);
        p = mem_lock(h);
        hb = lzss_decode_alloc(p, "OP1D BUF");
        mem_unlock(h);
        handle_free(&h);
        for (i = 0; i < 16; i++) {
            g_pal_target[i].r = (g_op_pal2[i][0] << 8) / 15;
            g_pal_target[i].g = (g_op_pal2[i][1] << 8) / 15;
            g_pal_target[i].b = (g_op_pal2[i][2] << 8) / 15;
        }
    }
    k = 0;
    if (!skip) {
        screen_clear_front(g_front_buffer);
        pa = mem_lock(ha);
        pb = mem_lock(hb);
        dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
        x = 0;
        over = dst + 192;
        step = slow ? 2 : 4;
        while (1) {
            t = tick_now();
            if (slow) {
                if (x < 64 && (x & 3) == 0 && k < 15) {
                    k++;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
                if (x >= 96 && (x & 3) == 0 && k > 0) {
                    k--;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
            } else {
                if (x < 64 && k < 15) {
                    k++;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
                if (x >= 96 && k > 0) {
                    k--;
                    pal_mix(k * g_fade_steps / 15, 0);
                }
            }
            slide_in(dst, pb, 1, x + 176);
            overlay_or(over, pa, x);
            if (wait_since_key(t, step)) {
                skip = 1;
                break;
            }
            x += step;
            present_all(0);
            if (x >= 160)
                break;
        }
        mem_unlock(g_front_buffer);
        mem_unlock(hb);
        mem_unlock(ha);
        g_pal_shown = 1;
        for (; k >= 0; k--) {
            pal_mix(k * g_fade_steps / 15, 0);
            wait_ticks(2);
        }
        pal_black();
        screen_clear_front(g_front_buffer);
    }
    handle_free(&ha);
    handle_free(&hb);
    if (!skip)
        skip = opening_clouds(1);
    return skip == 0;
}

