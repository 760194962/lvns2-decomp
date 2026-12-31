extern int z0,z1,z2,z3,z4,z5,z6,z7,z8,z9,z10,z11,z12,z13,z14,z15,z16,z17,z18,z19,z20,z21,z22,z23;
/* Runs a menu: draws the items, follows the mouse, returns the choice */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// SYMBOL 0x41D744 g_mode
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D75C g_pal_shown


BYTE *script_run(short x, short y, BYTE *text, short col, short a, int b, int c);

#define SCALE_X(v) ((v) * g_window_w / g_view_w)
#define SCALE_Y(v) ((v) * g_window_h / g_view_h)


extern WORD g_msg_end;
void  rect_copy(RECT *d, RECT *s);
extern WORD g_view_w;
extern WORD g_view_h;
void  rclick_menu(void);
void  pal_dim_in(void);
void  mouse_move(WORD x, WORD y);
void  present_all(RECT *r);
extern WORD g_mouse_y;
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern WORD g_window_w;
extern BYTE g_pal_shown;
void  rect_union(RECT *d, RECT *s);
extern WORD g_window_h;
extern WORD g_mouse_x;
extern WORD g_input_flags;
extern WORD g_mode;
void  input_clear(void);
void  msg_redraw(BYTE *end);

extern int ctx_menu_run_0,ctx_menu_run_1,ctx_menu_run_2,ctx_menu_run_3,ctx_menu_run_4,ctx_menu_run_5,ctx_menu_run_6,ctx_menu_run_7,ctx_menu_run_8,ctx_menu_run_9,ctx_menu_run_10,ctx_menu_run_11,ctx_menu_run_12,ctx_menu_run_13,ctx_menu_run_14,ctx_menu_run_15,ctx_menu_run_16,ctx_menu_run_17,ctx_menu_run_18,ctx_menu_run_19,ctx_menu_run_20,ctx_menu_run_21,ctx_menu_run_22,ctx_menu_run_23,ctx_menu_run_24,ctx_menu_run_25,ctx_menu_run_26;
// FUNCTION 0x40B990
short menu_run(BYTE **items, short n, BYTE *enable, short def, short cancel, short game)
{
    RECT *r;
    int k;
    int unused[1];
    WORD color;
    char first;
    BYTE *p;
    short cur;
    short unused2;
    short x;
    short i;
    int m;
    RECT rc[12];
    short pos[12][2];
    short y;
    short c;


    first = 1;
    if (n > 12)
        n = 12;
    cur = def;
    for (;;) {
        if (first) {
            for (i = 0; i < n; i++) {
                int m = i;

                rect_set(&g_dirty_rect, 640, 400, 0, 0);
                if (!enable[i])
                    c = 4;
                else if (i == cur)
                    c = 15;
                else
                    c = 4;
                p = items[i];
                pos[i][0] = *(short *)&g_state.menu_x;
                pos[i][1] = *(short *)&g_state.menu_y;
                script_run(g_state.menu_x, g_state.menu_y, items[i], c, 0, 0, 0);
                rect_copy(rc + i, &g_dirty_rect);
                g_state.menu_y += 4;
            }
            first = 0;
            for (i = 0; i < n; i++)
                rect_union(&g_dirty_rect, &rc[i]);
            present_all(&g_dirty_rect);
            if (g_pal_shown == 0)
                pal_dim_in();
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
            x = SCALE_X((WORD)((rc[cur].right + rc[cur].left) / 2));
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
            x = SCALE_X((WORD)((rc[cur].right + rc[cur].left) / 2));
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
