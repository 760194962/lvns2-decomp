/* Redraws text already read: the current message, and the message log */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41DB64 g_view_no
// SYMBOL 0x41DB68 g_view_text
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y

extern State   g_kept;
extern HGLOBAL g_scn_text, g_view_text;
extern BYTE    g_view_no;
extern WORD    g_window_h, g_mouse_x, g_mouse_y, g_input_flags;

void  glyph_draw(short x, short y, short no, WORD col, WORD shadow);
void  text_redraw(WORD left, WORD y, BYTE *p, WORD col, WORD shadow);
void  trans_cut(void);
void  view_load(BYTE no);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
int   mem_free(HGLOBAL h);
void  present_all(RECT *r);
void  wait_ticks(short n);
void  mouse_move(WORD x, WORD y);
void  input_clear(void);

extern int ctx_log_view_0,ctx_log_view_1,ctx_log_view_2,ctx_log_view_3;
// FUNCTION 0x4099C0
void log_view(void)
{
    BYTE *p;
    BYTE  drawn, lower;
    WORD  c, n, last;

    trans_cut();
    if (g_state.log_count >= 2) {
        n = g_state.log_count - 2;
        lower = 0;
        g_view_text = 0;
        last = 0xFFFF;
        g_view_no = 0xFF;
        drawn = 1;
        while (1) {
            if (last != n) {
                trans_cut();
                view_load(g_state.log[n].scn);
                p = mem_wire(g_view_text);
                p += ((WORD *)p)[g_state.log[n].msg + 1];
                text_redraw(16, 10, p, 15, 0);
                last = n;
                drawn = 0xFF;
            }
            if (drawn != lower) {
                c = lower ? 4 : 15;
                if (n == 0)
                    c = 0;
                glyph_draw(608, 4, 0xE0, c, 0);
                c = lower ? 15 : 4;
                if (g_state.log_count - 2 <= n)
                    c = 0;
                glyph_draw(608, 372, 0xE1, c, 0);
                drawn = lower;
                present_all(&g_dirty_rect);
            }
            wait_ticks(2);
            lower = g_mouse_y < g_window_h / 2 ? 0 : 1;
            if (g_input_flags & 0x50)
                break;
            if (g_input_flags & 1) {
                if (n) {
                    mouse_move(620, 16);
                    lower = 0;
                    g_input_flags |= 0x20;
                }
                g_input_flags &= ~1;
            } else if (g_input_flags & 4) {
                if (g_state.log_count - 2 > n) {
                    mouse_move(620, 384);
                    lower = 1;
                    g_input_flags |= 0x20;
                }
                g_input_flags &= ~4;
            }
            if (g_input_flags & 0x20) {
                if (!lower) {
                    if (n)
                        n--;
                } else {
                    if (g_state.log_count - 2 > n)
                        n++;
                }
                input_clear();
            }
            pump_messages();
        }
        if (g_view_text) {
            mem_unwire(g_view_text);
            mem_free(g_view_text);
            g_view_text = 0;
        }
        trans_cut();
    }
}

extern int ctx_msg_redraw_0,ctx_msg_redraw_1,ctx_msg_redraw_2,ctx_msg_redraw_3,ctx_msg_redraw_4,ctx_msg_redraw_5;
// FUNCTION 0x402080
void msg_redraw(BYTE *end)
{
    BYTE *p;
    WORD wrapped;
    WORD n;
    int i;
    WORD c;


    p = (BYTE *)mem_lock(g_scn_text) + g_kept.text_off;
    mem_unlock(g_scn_text);
    g_state.text_off = g_kept.text_off;
    g_state.menu_x = g_kept.menu_x;
    g_state.menu_y = g_kept.menu_y;
    g_state.col = g_kept.col;
    g_state.shadow = g_kept.shadow;
    while (p != end) {
        c = *p++;
        if (c == 0xAF)
            break;
        if (c >= 0x20) {
            switch ((BYTE)c) {
            case 0x30: case 0x31: case 0x33: case 0x34: case 0x35: case 0x36: case 0x3A: case 0x3B: case 0x3C:
                p++;
                break;
            case 0x37:
                p += 2;
                break;
            case 0x38:
                p += 2;
                break;
            case 0x39:
                p++;
                break;
            case 0x4B: case 0x4C:
                p += 2;
                break;
            case 0x61: case 0x65: case 0x6A:
                i = 0;
                break;
            case 0x62: case 0x63: case 0x67: case 0x68: case 0x6B: case 0x6C:
                p++;
                break;
            case 0x82: case 0x86:
                i = 0;
                break;
            case 0x80: case 0x83: case 0x84: case 0x87:
                p++;
                break;
            case 0xA0: case 0xA4: case 0xA5:
                p++;
                break;
            case 0xA2:
                p += 2;
                break;
            case 0xB0:                  /* new line */
                if (!wrapped) {
                    g_state.menu_x = g_kept.menu_x;
                    g_state.menu_y += 30;
                }
                break;
            case 0xB1:                  /* new line, no indent */
                g_state.menu_x = 0;
                if (!wrapped)
                    g_state.menu_y += 30;
                break;
            case 0xB4:
                g_state.col = *p++;
                break;
            case 0xB5:
                g_state.shadow = *p++;
                break;
            case 0xB3: case 0xBC:
                i = 0;
                break;
            case 0xB6:
                p++;
                break;
            case 0xB7:
                p++;
                break;
            case 0xB9: case 0xBA:       /* set x, y */
                n = *p++;
                if (c == 0xB9) {
                    g_kept.menu_x = g_state.menu_x = n * 8;
                } else {
                    n += *p++ << 8;
                    g_kept.menu_y = g_state.menu_y = n;
                }
                break;
            case 0xBD: case 0xBE: case 0xBF: case 0xC0:
                p += 3;
                break;
            case 0xC1: case 0xC2: case 0xC3:
                p += 2;
                break;
            case 0xC4:
                p += 5;
                break;
            case 0xC5: case 0xC6:
                p += 6;
                break;
            case 0xCA:
                i = 0;
                break;
            case 0xC8: case 0xCC:
                p += 2;
                break;
            }
        } else {
            c <<= 8;
            c += *p++;
            wrapped = 0;
            if (g_state.menu_x >= 592) {
                g_state.menu_x = g_kept.menu_x;
                g_state.menu_y += 30;
                wrapped = 1;
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                glyph_draw(g_state.menu_x, g_state.menu_y, c, g_state.col, g_state.shadow);
            }
            g_state.menu_x += 24;
        }
    }
    InvalidateRect(g_hwnd, 0, 0);
}

extern int ctx_text_redraw_0,ctx_text_redraw_1,ctx_text_redraw_2,ctx_text_redraw_3,ctx_text_redraw_4,ctx_text_redraw_5,ctx_text_redraw_6,ctx_text_redraw_7,ctx_text_redraw_8,ctx_text_redraw_9,ctx_text_redraw_10,ctx_text_redraw_11,ctx_text_redraw_12,ctx_text_redraw_13,ctx_text_redraw_14,ctx_text_redraw_15,ctx_text_redraw_16;
// FUNCTION 0x402420
void text_redraw(WORD left, WORD top, BYTE *p, WORD col, WORD shadow)
{
    WORD wrapped;
    int i;
    WORD c;
    WORD x;
    WORD y;
    WORD n;



    y = top;
    x = left;
    while ((c = *p++) != 0xAF) {
        if (c >= 0x20) {
            switch ((BYTE)c) {
            case 0x30: case 0x31: case 0x33: case 0x34: case 0x35: case 0x36: case 0x3A: case 0x3B: case 0x3C:
                p++;
                break;
            case 0x37:
                p += 2;
                break;
            case 0x38:
                p += 2;
                break;
            case 0x39:
                p++;
                break;
            case 0x4B: case 0x4C:
                p += 2;
                break;
            case 0x61: case 0x65: case 0x6A:
                i = 0;
                break;
            case 0x62: case 0x63: case 0x67: case 0x68: case 0x6B: case 0x6C:
                p++;
                break;
            case 0x82: case 0x86:
                i = 0;
                break;
            case 0x80: case 0x83: case 0x84: case 0x87:
                p++;
                break;
            case 0xA0: case 0xA4: case 0xA5:
                p++;
                break;
            case 0xA2:
                p += 2;
                break;
            case 0xB0:                  /* new line */
                if (!wrapped) {
                    x = left;
                    y += 30;
                }
                break;
            case 0xB1:                  /* new line, no indent */
                x = 0;
                if (!wrapped)
                    y += 30;
                break;
            case 0xB4:
                col = *p++;
                break;
            case 0xB5:
                shadow = *p++;
                break;
            case 0xB3: case 0xBC:
                i = 0;
                break;
            case 0xB6:
                p++;
                break;
            case 0xB7:
                p++;
                break;
            case 0xB9: case 0xBA:       /* set x, y */
                n = *p++;
                if (c == 0xB9) {
                    x = n * 8;
                } else {
                    n += *p++ << 8;
                    y = n;
                }
                break;
            case 0xBD: case 0xBE: case 0xBF: case 0xC0:
                p += 3;
                break;
            case 0xC1: case 0xC2: case 0xC3:
                p += 2;
                break;
            case 0xC4:
                p += 5;
                break;
            case 0xC5: case 0xC6:
                p += 6;
                break;
            case 0xCA:
                i = 0;
                break;
            case 0xC8: case 0xCC:
                p += 2;
                break;
            }
        } else {
            c = *p++ + (c << 8);
            wrapped = 0;
            if (x >= 592) {
                x = left;
                y += 30;
                wrapped = 1;
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                glyph_draw(x, y, c, col, shadow);
            }
            x += 24;
        }
    }
    InvalidateRect(g_hwnd, 0, 0);
}
