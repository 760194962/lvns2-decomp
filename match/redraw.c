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

// ?FUNCTION 0x405F30
void msg_redraw(BYTE *end)
{
    BYTE *p;
    WORD  c, n;
    short wrapped;

    p = (BYTE *)mem_lock(g_scn_text) + g_kept.text_off;
    mem_unlock(g_scn_text);
    g_state.text_off = g_kept.text_off;
    g_state.menu_x = g_kept.menu_x;
    g_state.menu_y = g_kept.menu_y;
    g_state.col = g_kept.col;
    g_state.shadow = g_kept.shadow;
    while (p != end) {
        c = *p++;
        if (c == '$')
            break;
        if (c < 0x80) {
            switch ((BYTE)c) {
            case 'A':
            case 'a':
                p += 9;
                break;
            case 'B':
            case 'E':
            case 'H':
            case 'V':
                p += 6;
                break;
            case 'C':
            case 'D':
            case 'c':
                p += 3;
                break;
            case 'M':
                if (*p != 's' && *p != 'f' && *p != 'w') {
                    if (*p == 'n')
                        p += 3;
                    else
                        p += 2;
                } else {
                    p++;
                }
                break;
            case 'P':
                n = *p++;
                switch (n) {
                default:
                    p += 3;
                    break;
                case 'c':
                case 'd':
                case 'l':
                    p += 2;
                    break;
                case 'f':
                case 's':
                case 'w':
                    break;
                }
                break;
            case 'S':
                p += 9;
                break;
            case 'X':
            case 'Y':
                n = *p++ - '0';
                while (*p >= '0' && *p <= '9')
                    n = n * 10 + *p++ - '0';
                if (c == 'X')
                    g_kept.menu_x = g_state.menu_x = n * 8;
                else
                    g_kept.menu_y = g_state.menu_y = n;
                break;
            case 'b':
                n = *p++ - '0';
                if (n > 9)
                    n += 0xD9;
                g_state.shadow = n;
                break;
            case 'f':
                n = *p++ - '0';
                if (n > 9)
                    n += 0xD9;
                g_state.col = n;
                break;
            case 'm':
                g_state.menu_x = 0;
                if (!wrapped)
                    g_state.menu_y += 30;
                break;
            case 'r':
                if (!wrapped) {
                    g_state.menu_x = g_kept.menu_x;
                    g_state.menu_y += 30;
                }
                break;
            }
        } else {
            c = ((c - 0x80) << 8) + *p++;
            wrapped = 0;
            if (c == 0x57 || c == 0x58) {
                if (g_state.menu_x >= 616) {
                    g_state.menu_x = g_kept.menu_x;
wrapped = 1;
g_state.menu_y += 30;
                }
            } else if (g_state.menu_x >= 592) {
                g_state.menu_x = g_kept.menu_x;
wrapped = 1;
g_state.menu_y += 30;
            }
            if (c) {
                if (c == 0x7FFF)
                    c = 0;
                glyph_draw(g_state.menu_x, g_state.menu_y, c, g_state.col, g_state.shadow);
            }
            g_state.menu_x += 24;
        }
    }
    InvalidateRect(g_hwnd, 0, 0);
}

// FUNCTION 0x402420
void text_redraw(WORD left, WORD top, BYTE *p, WORD col, WORD shadow)
{
    WORD c;
    WORD n;
    WORD x;
    WORD wrapped;
    WORD y;

    y = top;
    x = left;
    while ((c = *p++) != '$') {
        if (c < 0x80) {
            switch ((BYTE)c) {
            case 'A':
            case 'a':
                p += 9;
                break;
            case 'B':
            case 'E':
            case 'H':
            case 'V':
                p += 6;
                break;
            case 'C':
            case 'D':
            case 'c':
                p += 3;
                break;
            case 'M':
                if (*p != 's' && *p != 'f' && *p != 'w') {
                    if (*p == 'n')
                        p += 3;
                    else
                        p += 2;
                } else {
                    p++;
                }
                break;
            case 'P':
                switch (c = *p++) {
                default:
                    p += 3;
                    break;
                case 'c':
                case 'd':
                case 'l':
                    p += 2;
                    break;
                case 'f':
                case 's':
                case 'w':
                    break;
                }
                break;
            case 'S':
                p += 9;
                break;
            case 'X':
            case 'Y':
                n = *p++ - '0';
                while (*p >= '0' && *p <= '9')
                    n = n * 10 + *p++ - '0';
                if (c == 'X') {
                    n *= 8;
                    x = n;
                    left = n;
                }
                else
                    y = n;
                break;
            case 'b':
                n = *p++ - '0';
                if (n > 9)
                    n += 0xD9;
                shadow = n;
                break;
            case 'f':
                n = *p++ - '0';
                if (n > 9)
                    n += 0xD9;
                col = n;
                break;
            case 'm':
                x = 0;
                if (!wrapped)
                    y += 30;
                break;
            case 'r':
                if (!wrapped) {
                    x = left;
                    y += 30;
                }
                break;
            }
        } else {
            c = ((c - 0x80) << 8) + *p++;
            wrapped = 0;
            if (c != 0x57 && c != 0x58) {
                if (x >= 592) {
                    wrapped = 1;
                    x = left;
                    y += 30;
                }
            } else if (x >= 616) {
                wrapped = 1;
                x = left;
                y += 30;
            }
            if (c) {
                if (c == 0x7FFF)
                    c = 0;
                glyph_draw((short)x, y, c, col, shadow);
            }
            x = x + 24;
        }
    }
    InvalidateRect(g_hwnd, 0, 0);
}
