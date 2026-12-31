/* Messages typed over a moving picture */
#include "match.h"
#include "state.h"

// SYMBOL 0x41EB82 g_cursor_shown
// SYMBOL 0x41EB84 g_ov_offset
// SYMBOL 0x41EB86 g_ov_wrapped
// SYMBOL 0x41EB88 g_ov_speed
// SYMBOL 0x41EB8A g_cursor_on
// SYMBOL 0x41EB8C g_ov_delay
// SYMBOL 0x41EB8E g_cursor_glyph
// SYMBOL 0x41EB90 g_cursor_wait
// SYMBOL 0x41EB92 g_ov_left
// SYMBOL 0x41EB94 g_ov_top
// SYMBOL 0x41EB96 g_cursor_x
// SYMBOL 0x41EB98 g_cursor_y
// SYMBOL 0x41EB9A g_ov_col
// SYMBOL 0x41EB9C g_ov_shadow
// SYMBOL 0x41A578 g_ov_active
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41DA28 g_can_skip
// SYMBOL 0x41D8CE g_skip_on

extern WORD    g_ov_offset, g_ov_wrapped, g_ov_left, g_ov_top, g_ov_col, g_ov_shadow;
extern WORD    g_cursor_on, g_cursor_glyph, g_cursor_wait, g_cursor_x, g_cursor_y;
extern WORD    g_skip_on, g_can_skip;
extern BYTE    g_ov_speed, g_ov_delay, g_ov_active;
extern HGLOBAL g_scn_text;

void *mem_lock_once(HGLOBAL h);
void  cursor_blink(void);
void  input_clear(void);
void  glyph_draw(short x, short y, short no, WORD col, WORD shadow);

// FUNCTION 0x407040
void msg_overlay_step(void)
{
    BYTE *p;
    WORD  c, n;
    BYTE  v;
    short stop;

    stop = 0;
    if (g_ov_delay) {
        g_ov_delay--;
        return;
    }
    if (g_cursor_on) {
        cursor_blink();
        return;
    }
    p = (BYTE *)mem_lock_once(g_scn_text) + g_ov_offset;
    do {
        c = *p++;
        if (c == '$') {
            g_ov_active = 0;
        } else if (c < 0x80) {
            switch ((BYTE)c) {
            case 'X':
            case 'Y':
                n = *p++ - '0';
                while (*p >= '0' && *p <= '9')
                    n = n * 10 + *p++ - '0';
                if (c == 'X')
                    g_ov_left = g_cursor_x = n;
                else
                    g_ov_top = g_cursor_y = n;
                break;
            case 'b':
                v = *p++ - '0';
                if (v > 9)
                    v -= 0x27;
                g_ov_col = v;
                break;
            case 'c':
                v = *p++ - '0';
                if (v > 9)
                    v -= 0x27;
                g_ov_shadow = v;
                break;
            case 'k':
                if (!g_skip && !(g_skip_on && g_can_skip)) {
                    g_cursor_wait = 4;
                    g_cursor_glyph = 0x66;
                    g_cursor_on = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 'm':
                g_cursor_x = 0;
                if (!g_ov_wrapped)
                    g_cursor_y += 30;
                break;
            case 'p':
                if (!g_skip) {
                    g_cursor_wait = 4;
                    g_cursor_glyph = 0x67;
                    g_cursor_on = 1;
                    input_clear();
                    stop = 1;
                }
                break;
            case 'r':
                if (!g_ov_wrapped) {
                    g_cursor_x = g_ov_left;
                    g_cursor_y += 30;
                }
                break;
            case 's':
                g_ov_speed = *p++ - '0';
                if (g_ov_speed > 9)
                    g_ov_speed -= 0x27;
                break;
            }
        } else {
            c = ((c - 0x80) << 8) + *p++;
            g_ov_wrapped = 0;
            if (c == 0x57 || c == 0x58) {
                if (g_cursor_x >= 616) {
                    g_cursor_x = g_ov_left;
                    g_cursor_y += 30;
                    g_ov_wrapped = 1;
                }
            } else if (g_cursor_x >= 592) {
                g_cursor_x = g_ov_left;
                g_cursor_y += 30;
                g_ov_wrapped = 1;
            }
            if (c) {
                if (c == 0x7FFF)
                    c = 0;
                glyph_draw(g_cursor_x, g_cursor_y, c, 8, 4);
                g_ov_delay = g_ov_speed;
            }
            g_cursor_x += 24;
        }
        if (!g_ov_active)
            break;
        if (!g_skip && !(g_skip_on && g_can_skip))
            break;
    } while (stop != 1);
    g_ov_offset = p - (BYTE *)mem_lock_once(g_scn_text);
}
