/* Start of the text overlay. Shared with To Heart (LVNS3) */
#include "match.h"

// SYMBOL 0x41A4F8 g_overlay_step

extern WORD g_cursor_y;
extern BYTE g_ov_speed;
extern WORD g_ov_offset;
extern BYTE g_ov_active;
extern WORD g_cursor_glyph;
extern WORD g_ov_shadow;
extern WORD g_ov_col;
extern WORD g_cursor_wait;
extern WORD g_ov_top;
extern WORD g_cursor_shown;
extern BYTE g_ov_delay;
extern WORD g_cursor_x;
extern WORD g_cursor_on;
extern WORD g_ov_wrapped;
extern WORD g_ov_left;
extern HGLOBAL g_scn_text;
void   *mem_lock_once(HGLOBAL h);
void    input_clear(void);
void    msg_overlay_step(void);
extern void (*g_overlay_step)(void);

// FUNCTION 0x406FA0
void msg_overlay_init(WORD x, WORD y, BYTE *src, WORD col, WORD shadow)
{
    g_ov_offset = src - (BYTE *)mem_lock_once(g_scn_text);
    g_ov_left = g_cursor_x = x;
    g_ov_top = g_cursor_y = y;
    g_ov_col = col;
    g_ov_shadow = shadow;
    g_ov_speed = 0;
    g_ov_delay = 0;
    g_ov_wrapped = 0;
    g_cursor_on = 0;
    g_cursor_glyph = 0;
    g_cursor_shown = 0;
    g_cursor_wait = 0;
    g_overlay_step = msg_overlay_step;
    g_ov_active = 1;
    input_clear();
}
