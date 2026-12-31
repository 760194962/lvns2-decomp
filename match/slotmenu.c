/* Picking one of the three save slots */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23,zq24,zq25,zq26,zq27,zq28,zq29,zq30;
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x418B90 g_slot_names
// SYMBOL 0x4191B0 g_slot_empty
// SYMBOL 0x419198 g_slot_saved
// SYMBOL 0x4191A0 g_text_date
// SYMBOL 0x4191A8 g_text_time
// SYMBOL 0x4191C8 g_text_end
// SYMBOL 0x418E68 g_slot_titles
// SYMBOL 0x41D820 g_slot
// SYMBOL 0x41D878 g_low2
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// SYMBOL 0x41DA30 g_window_w
// SYMBOL 0x41DA32 g_window_h
// SYMBOL 0x41DA3C g_view_w
// SYMBOL 0x41DA3E g_view_h
// SYMBOL 0x41D6E8 g_input_flags
// SYMBOL 0x41D75C g_pal_shown

typedef struct {
    WORD year;
    BYTE month, day, hour, minute, second, scene, valid;
} SaveInfo;




#define SCALE_X(v) ((v) * g_window_w / g_view_w)
#define SCALE_Y(v) ((v) * g_window_h / g_view_h)


extern BYTE *g_slot_names[], *g_slot_titles[];
extern BYTE  g_slot_empty[], g_slot_saved[], g_text_date[], g_text_time[], g_text_end[];
extern BYTE  g_slot, g_input_flags, g_pal_shown;
extern WORD  g_low2, g_mouse_x, g_mouse_y, g_view_w, g_view_h;
extern volatile WORD g_window_w, g_window_h;    /* read again at every use */
void  rect_fill(HGLOBAL h, short x0, short y0, short x1, short y1, short col);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
BYTE *script_run(short x, short y, BYTE *text, WORD col, WORD shadow, int a, int b);
void  str_format(char *out, char *fmt, ...);
void  save_info(short slot, SaveInfo *o);
void  present_all(RECT *r);
void  mouse_move(WORD x, WORD y);
void  wait_ticks(short n);
void  pal_dim_in(short n);
void  input_clear(void);
void  slot_draw(short no, SaveInfo *info, WORD col, short shadow);

extern int p_0;
// FUNCTION 0x40B0A0
short slot_menu(short kind)
{
    WORD x;
    short sel;
    short prev;
    short i;
    RECT rc[3];
    WORD y;
    SaveInfo info[3];



    script_run(64, 8, g_slot_titles[kind], 15, 0, 0, 0);
    if (g_slot < 3)
        sel = g_slot;
    else
        sel = 0;
    for (i = 0; i < 3; i++) {
        save_info(i, &info[i]);
        slot_draw(i, &info[i], i == sel ? 15 : 4, 0);
        rect_set(&rc[i], 64, i * 120 + 40, 576, i * 120 + 160);
    }
    present_all(0);
    if (g_low2) {
        WORD  mx, my, tx, ty, cx, cy;
        short n;

        mx = g_mouse_x;
        my = g_mouse_y;
        if (sel == -1)
            ty = tx = 32;
        else {
            tx = rc[sel].right - 16;
            ty = rc[sel].top + 32;
        }
        for (n = 0; n < 16; n++) {
            if (mx != g_mouse_x || my != g_mouse_y)
                break;
            cx = SCALE_X(tx);
            cy = SCALE_Y(ty);
            if (abs(g_mouse_x - cx) <= 1 && abs(g_mouse_y - cy) <= 1)
                break;
            mx = (g_mouse_x + cx) / 2;
            my = (cy + g_mouse_y) / 2;
            mouse_move(mx, my);
            wait_ticks(1);
        }
        if (n >= 16) {
            mx = SCALE_X(tx);
            my = g_window_h * ty / g_view_h;
            mouse_move(mx, my);
        }
    }
    if (g_pal_shown == 0)
        pal_dim_in(1);
    prev = sel;
    for (;;) {
        if (prev != sel) {
            if (prev != -1)
                slot_draw(prev, &info[prev], 4, -1);
            if (sel != -1)
                slot_draw(sel, &info[sel], 15, -1);
            present_all(0);
        }
        prev = sel;
        sel = -1;
        for (i = 0; i < 3; i++) {
            if (SCALE_X(rc[i].left) <= g_mouse_x && SCALE_X(rc[i].right) >= g_mouse_x && SCALE_Y(rc[i].top) <= g_mouse_y && SCALE_Y(rc[i].bottom) >= g_mouse_y) {
                sel = i;
                break;
            }
        }
        if (g_input_flags & 0x10) {
            sel = -1;
            input_clear();
            break;
        }
        if (g_input_flags & 0x20) {
            input_clear();
            if (sel != -1)
                break;
        } else if (g_input_flags & 1) {
            sel = sel > 0 ? prev - 1 : 2;
            x = SCALE_X((WORD)(rc[sel].right - 16));
            y = SCALE_Y((WORD)(rc[sel].top + 32));
            mouse_move(x, y);
        } else if (g_input_flags & 4) {
            sel = sel < 2 ? prev + 1 : 0;
            x = SCALE_X((WORD)(rc[sel].right - 16));
            y = SCALE_Y((WORD)(rc[sel].top + 32));
            mouse_move(x, y);
        }
        pump_messages();
    }
    if (sel != -1)
        g_slot = (BYTE)sel;
    return sel;
}
