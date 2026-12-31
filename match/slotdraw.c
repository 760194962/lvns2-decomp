/* One save slot panel */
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

// FUNCTION 0x40AD70
void slot_draw(short no, SaveInfo *info, WORD col, short shadow)
{
    short a, b, y;
    char  buf[80];

    y = no * 120;
    a = y + 40;
    b = y + 43;
    if (shadow != -1)
        rect_fill(g_front_buffer, 64 + 2, a + 2, 575 + 2, b + 2, shadow);
    rect_fill(g_front_buffer, 64, a, 575, b, col);
    a = y + 44;
    b = y + 155;
    if (shadow != -1)
        rect_fill(g_front_buffer, 64 + 2, a + 2, 67 + 2, b + 2, shadow);
    rect_fill(g_front_buffer, 64, a, 67, b, col);
    a = y + 44;
    b = y + 155;
    if (shadow != -1)
        rect_fill(g_front_buffer, 572 + 2, a + 2, 575 + 2, b + 2, shadow);
    rect_fill(g_front_buffer, 572, a, 575, b, col);
    a = y + 152;
    b = a + 3;
    if (shadow != -1)
        rect_fill(g_front_buffer, 64 + 2, a + 2, 575 + 2, b + 2, shadow);
    rect_fill(g_front_buffer, 64, a, 575, b, col);
    script_run(96, y + 56, g_slot_names[no], col, shadow, 0, 0);
    if (!info->valid) {
        script_run(272, y + 86, g_slot_empty, col, shadow, 0, 0);
        return;
    }
    str_format(buf, "%c%c%!d%c", 0xB6, 0, info->scene + 1, g_text_end[0]);
    script_run(272, y + 56, (BYTE *)buf, col, shadow, 0, 0);
    script_run(g_state.menu_x, g_state.menu_y, g_slot_saved, col, shadow, 0, 0);
    str_format(buf, "%c%c%!4d%c%c%!2d%c%c%!2d%c%c%c", 0xB6, 0, info->year, g_text_date[0], g_text_date[1],
        info->month, g_text_date[2], g_text_date[3], info->day, g_text_date[4], g_text_date[5], g_text_end[0]);
    script_run(272, y + 86, (BYTE *)buf, col, shadow, 0, 0);
    str_format(buf, "%c%c%!2d%c%c%!2d%c%c%!2d%c%c%c", 0xB6, 0, info->hour, g_text_time[0], g_text_time[1],
        info->minute, g_text_time[2], g_text_time[3], info->second, g_text_time[4], g_text_time[5], g_text_end[0]);
    script_run(272, y + 116, (BYTE *)buf, col, shadow, 0, 0);
}
