/* Runs a menu: draws the items, follows the mouse, returns the choice */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// SYMBOL 0x41D744 g_mode
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D75C g_pal_shown
// SYMBOL 0x41D878 g_low2
// SYMBOL 0x41DA30 g_window_w
// SYMBOL 0x41DA32 g_window_h


BYTE *script_run(short x, short y, BYTE *text, short col, short a, int b, int c);

#define SCALE_X(v) ((v) * g_window_w / g_view_w)
#define SCALE_Y(v) ((v) * g_window_h / g_view_h)


extern WORD g_msg_end;
void  rect_copy(RECT *d, RECT *s);
extern WORD g_view_w;
extern WORD g_view_h;
void  rclick_menu(void);
void  pal_dim_in(short n);
void  wait_ticks(short n);
extern WORD g_low2;
void  mouse_move(WORD x, WORD y);
void  present_all(RECT *r);
extern WORD g_mouse_y;
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern volatile WORD g_window_w;     /* read again at every use */
extern BYTE g_pal_shown;
void  rect_union(RECT *d, RECT *s);
extern volatile WORD g_window_h;
extern WORD g_mouse_x;
extern WORD g_input_flags;
extern WORD g_mode;
void  input_clear(void);
void  msg_redraw(BYTE *end);

extern int ctx_menu_run_0,ctx_menu_run_1,ctx_menu_run_2,ctx_menu_run_3,ctx_menu_run_4,ctx_menu_run_5,ctx_menu_run_6,ctx_menu_run_7,ctx_menu_run_8,ctx_menu_run_9,ctx_menu_run_10,ctx_menu_run_11,ctx_menu_run_12,ctx_menu_run_13,ctx_menu_run_14,ctx_menu_run_15,ctx_menu_run_16,ctx_menu_run_17,ctx_menu_run_18,ctx_menu_run_19,ctx_menu_run_20,ctx_menu_run_21,ctx_menu_run_22,ctx_menu_run_23,ctx_menu_run_24,ctx_menu_run_25,ctx_menu_run_26,ctx_menu_run_27,ctx_menu_run_28,ctx_menu_run_29,ctx_menu_run_30,ctx_menu_run_31,ctx_menu_run_32,ctx_menu_run_33,ctx_menu_run_34,ctx_menu_run_35,ctx_menu_run_36,ctx_menu_run_37,ctx_menu_run_38,ctx_menu_run_39,ctx_menu_run_40,ctx_menu_run_41,ctx_menu_run_42,ctx_menu_run_43,ctx_menu_run_44,ctx_menu_run_45,ctx_menu_run_46,ctx_menu_run_47,ctx_menu_run_48,ctx_menu_run_49;
extern int ctx_menu_run_0,ctx_menu_run_1,ctx_menu_run_2,ctx_menu_run_3,ctx_menu_run_4,ctx_menu_run_5,ctx_menu_run_6,ctx_menu_run_7,ctx_menu_run_8,ctx_menu_run_9,ctx_menu_run_10,ctx_menu_run_11,ctx_menu_run_12,ctx_menu_run_13,ctx_menu_run_14,ctx_menu_run_15,ctx_menu_run_16,ctx_menu_run_17,ctx_menu_run_18,ctx_menu_run_19,ctx_menu_run_20,ctx_menu_run_21,ctx_menu_run_22,ctx_menu_run_23,ctx_menu_run_24,ctx_menu_run_25,ctx_menu_run_26,ctx_menu_run_27,ctx_menu_run_28,ctx_menu_run_29,ctx_menu_run_30,ctx_menu_run_31,ctx_menu_run_32,ctx_menu_run_33,ctx_menu_run_34,ctx_menu_run_35,ctx_menu_run_36,ctx_menu_run_37,ctx_menu_run_38,ctx_menu_run_39,ctx_menu_run_40,ctx_menu_run_41,ctx_menu_run_42,ctx_menu_run_43,ctx_menu_run_44,ctx_menu_run_45,ctx_menu_run_46,ctx_menu_run_47,ctx_menu_run_48,ctx_menu_run_49;
// FUNCTION 0x40B990
short menu_run(BYTE **items, short n, BYTE *enable, short def, short cancel, short game, short jump)
{
    short pos[12][2];
    BYTE *p;
    char first;
    int m;
    short x;
    short i;
    RECT rc[12];
    short cur;
    short y;
    WORD color;



    first = 1;
    if (n > 12)
        n = 12;
    cur = def;
    for (;;) {
        if (first) {
            for (i = 0; i < n; i++) {
                rect_set(&g_dirty_rect, 640, 400, 0, 0);
                if (enable[i])
                    color = cur == i ? 15 : 4;
                else
                    color = 4;
                p = items[i];
                for (;;) {
                    if (*p == 0xB9) {
                        p++;
                        g_state.menu_x = *p * 8;
                        p++;
                    } else if (*p == 0xBA) {
                        p++;
                        g_state.menu_y = *p;
                        p++;
                        g_state.menu_y += (*p << 8);
                        p++;
                    } else
                        break;
                }
                pos[i][0] = *(short *)&g_state.menu_x;
                pos[i][1] = *(short *)&g_state.menu_y;
                script_run(g_state.menu_x, g_state.menu_y, p, color, 0, 0, 0);
                rect_copy(rc + i, &g_dirty_rect);
                g_state.menu_y += 4;
            }
            first = 0;
            for (i = 0; i < n; i++)
                rect_union(&g_dirty_rect, &rc[i]);
            present_all(&g_dirty_rect);
            if (g_low2 && jump) {
                WORD  tx, ty, mx, my, cx, cy;
                short k;

                mx = g_mouse_x;
                my = g_mouse_y;
                if (cur == -1) {
                    tx = rc[0].left - 16;
                    ty = (rc[0].bottom + rc[0].top) / 2;
                } else {
                    tx = rc[cur].left + 8;
                    ty = (rc[cur].top + rc[cur].bottom) / 2;
                }
                for (k = 0; k < 16; k++) {
                    if (g_mouse_x != mx || g_mouse_y != my)
                        break;
                    cx = g_window_w * tx / g_view_w;
                    cy = g_window_h * ty / g_view_h;
                    if (abs(g_mouse_x - cx) <= 1 && abs(g_mouse_y - cy) <= 1)
                        break;
                    mx = (g_mouse_x + cx) / 2;
                    my = (cy + g_mouse_y) / 2;
                    mouse_move(mx, my);
                    wait_ticks(1);
                }
                if (k >= 16) {
                    mx = g_window_w * tx / g_view_w;
                    my = g_window_h * ty / g_view_h;
                    mouse_move(mx, my);
                }
            }
            if (g_pal_shown == 0)
                pal_dim_in(1);
        }
        if (cur != def) {
            rect_set(&g_dirty_rect, 640, 400, 0, 0);
            if (def >= 0)
                script_run(pos[def][0], pos[def][1], items[def], 4, 0, 0, 0);
            if (cur >= 0) {
                color = enable[cur] ? 15 : 4;
                script_run(pos[cur][0], pos[cur][1], items[cur], color, 0, 0, 0);
            }
            present_all(&g_dirty_rect);
        }
        def = cur;
        cur = -1;
        for (i = 0; i < n; i++) {
            m = i;
            if (SCALE_X(rc[m].left) <= g_mouse_x && SCALE_X(rc[m].right) >= g_mouse_x && SCALE_Y(rc[m].top) <= g_mouse_y && SCALE_Y(rc[m].bottom) >= g_mouse_y) {
                cur = i;
                break;
            }
        }
        if (g_input_flags & 9) {
            if (cur == -1)
                cur = n - 1;
            else {
                cur += n - 1;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)(rc[cur].left + 8));
            y = SCALE_Y((WORD)((rc[cur].top + rc[cur].bottom) / 2));
            mouse_move(x, y);
        } else if (g_input_flags & 6) {
            if (cur == -1)
                cur = 0;
            else {
                cur++;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)(rc[cur].left + 8));
            y = SCALE_Y((WORD)((rc[cur].top + rc[cur].bottom) / 2));
            mouse_move(x, y);
        }
        if (g_input_flags & 0x10) {
            input_clear();
            if (game && g_mode == 4) {
                rclick_menu();
                if (g_msg_end) {
                    cur = -1;
                    break;
                }
                msg_redraw(items[0]);
                g_state.menu_y += 12;
                present_all(&g_dirty_rect);
                first = 1;
            }
            if (cancel) {
                cur = -1;
                break;
            }
        } else if (g_input_flags & 0x20) {
            input_clear();
            if (cur != -1 && enable[cur]) {
                script_run(pos[cur][0], pos[cur][1], items[cur], 15, 0, 0, 0);
                present_all(&g_dirty_rect);
                break;
            }
        }
        pump_messages();
    }
    return cur;
}
