#include "match.h"
#include "state.h"

// SYMBOL 0x40D170 handle_free
// SYMBOL 0x40D220 pump_messages
// SYMBOL 0x406600 mem_lock
// SYMBOL 0x406620 mem_unlock
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41A5A7 g_chr_l
// SYMBOL 0x41A5A5 g_chr_c
// SYMBOL 0x41A5B6 g_chr_r
// SYMBOL 0x41A63E g_menu_x
// SYMBOL 0x41A640 g_menu_y
// SYMBOL 0x40B990 menu_run
// SYMBOL 0x418210 g_title_flags
// SYMBOL 0x418B48 g_title_items
// SYMBOL 0x412B60 fade_out
// SYMBOL 0x40D5C0 screen_clear_front
// SYMBOL 0x40D620 buffer_clear
// SYMBOL 0x411C40 trans_a
// SYMBOL 0x411EA0 trans_b
// SYMBOL 0x41877C g_save_cur
// SYMBOL 0x418780 g_save_a
// SYMBOL 0x418784 g_save_b
// SYMBOL 0x41D754 g_save_valid
// SYMBOL 0x41A5AA g_scn_no
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41A540 g_font
// SYMBOL 0x40D670 buffer_copy
// SYMBOL 0x40DB70 present_all
// SYMBOL 0x413320 pal_black
// SYMBOL 0x413100 pal_fade_in
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41D6E8 g_input_flags
// SYMBOL 0x41D6E0 g_bg_image
// SYMBOL 0x41A5B3 g_bg_no
// SYMBOL 0x40D520 rect_fill

extern BYTE  g_chr_l, g_chr_c, g_chr_r;
extern short g_menu_x, g_menu_y;
extern char *g_title_items[], g_title_flags[];
extern char *g_save_cur, *g_save_a, *g_save_b;
extern BYTE  g_save_valid, g_scn_no, g_bg_no;
extern HGLOBAL g_scn_event, g_scn_text, g_font, g_bg_image;
extern WORD  g_input_flags;

int  menu_run(char **items, int n, char *flags, int def, int a, int b, int c);
void fade_out(short n);
void pal_fade_out(short n);
// SYMBOL 0x413170 pal_fade_out
// SYMBOL 0x41D75C g_pal_shown
extern BYTE g_pal_shown;
void screen_clear_front(HGLOBAL h);
void buffer_clear(HGLOBAL h);
void trans_a(void);
void trans_b(void);
void buffer_copy(HGLOBAL d, HGLOBAL s);
void present_all(int now);
void pal_black(void);
void pal_fade_in(int n);
void rect_fill(HGLOBAL h, int x0, int y0, int x1, int y1, short col);

// ?FUNCTION 0x401980
void nop_401980(void)
{
}

// FUNCTION 0x408570
short title_menu(int def)
{
    g_menu_x = 240;
    g_menu_y = 248;
    return menu_run(g_title_items, 5, g_title_flags, def, 0, 0, 1);
}

// FUNCTION 0x40FF80
void scene_clear(void)
{
    if (g_pal_shown == 1)
        pal_fade_out(1);
    else
        fade_out(1);
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}

// FUNCTION 0x410990
void scene_clear_a(void)
{
    if (g_state.a57 == 0)
        buffer_clear(g_back_buffer);
    else
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
    trans_a();
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}

// FUNCTION 0x4109F0
void scene_clear_b(void)
{
    if (g_state.a57 == 0)
        buffer_clear(g_back_buffer);
    else
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
    trans_b();
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}

// FUNCTION 0x410EC0
void scene_clear_now(void)
{
    if (g_state.a57 == 0) {
        screen_clear_front(g_front_buffer);
        buffer_clear(g_back_buffer);
    } else {
        rect_fill(g_front_buffer, 0, 0, 639, 399, 16);
        rect_fill(g_back_buffer, 0, 0, 639, 399, 16);
        present_all(0);
    }
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}

// FUNCTION 0x40E0B0
void state_keep_b(void)
{
    short i;

    for (i = 0; i < 4206u; i++)
        g_save_b[i] = g_save_cur[i];
}

// FUNCTION 0x40E0E0
void state_keep_a(void)
{
    short i;

    for (i = 0; i < 4206u; i++)
        g_save_a[i] = g_save_cur[i];
    g_save_valid = 1;
}

extern int ctx_scn_free_0;
// FUNCTION 0x411820
void scn_free(BYTE no)
{
    if (no != g_state.scn_no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        g_scn_no = 0xFF;
    }
}

// FUNCTION 0x411850
void trans_cut(void)
{
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
}

// FUNCTION 0x408220
void font_free(void)
{
    handle_free(&g_font);
}

// FUNCTION 0x402D80
void trans_cut_fade(void)
{
    pal_black();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pump_messages();
    pal_fade_in(1);
}

// FUNCTION 0x40D480
void rect_grow(RECT *r, int x0, int y0, int x1, int y1)
{
    if (r->left > x0)
        r->left = x0;
    if (r->top > y0)
        r->top = y0;
    if (r->right < x1)
        r->right = x1;
    if (r->bottom < y1)
        r->bottom = y1;
}

extern int ctx_wait_ticks_0,ctx_wait_ticks_1,ctx_wait_ticks_2,ctx_wait_ticks_3,ctx_wait_ticks_4,ctx_wait_ticks_5,ctx_wait_ticks_6,ctx_wait_ticks_7,ctx_wait_ticks_8,ctx_wait_ticks_9,ctx_wait_ticks_10,ctx_wait_ticks_11,ctx_wait_ticks_12,ctx_wait_ticks_13;
// FUNCTION 0x40D9A0
void wait_ticks(short n)
{
    int t;

    if (n == 0)
        return;
    t = GetTickCount();
    do {
        pump_messages();
        if (abs((int)GetTickCount() - t) > n * 10)
            break;
    } while (g_skip != 1);
}

// FUNCTION 0x40D9F0
DWORD tick_now(void)
{
    return GetTickCount();
}

// FUNCTION 0x40DB60
void input_clear(void)
{
    g_input_flags = 0;
}

// FUNCTION 0x40DC50
int str_same(char *a, char *b, int exact)
{
    int  same = 1;
    char x, y;

    do {
        x = *a++;
        y = *b++;
        if (!exact) {
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
        }
        if (y != x) {
            same = 0;
            break;
        }
    } while (x);
    return same;
}

// FUNCTION 0x406A20
void bg_free(void)
{
    handle_free(&g_bg_image);
    g_bg_no = 0xFF;
}

// FUNCTION 0x406A40
void bg_fill(WORD col)
{
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
    rect_fill(g_back_buffer, 0, 0, 639, 399, (short)(col & 15));
}

// FUNCTION 0x409750
char ret_zero(void)
{
    return 0;
}
