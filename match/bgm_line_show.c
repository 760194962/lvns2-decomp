extern int z0,z1,z2,z3,z4,z5,z6,z7,z8,z9,z10,z11,z12,z13,z14,z15;
/* Yes/no question, hex digits, message commands, BGM test line */
#include "match.h"
#include "state.h"

// SYMBOL 0x419170 g_fmt_fw_digits
extern BYTE g_fmt_fw_digits[];

// SYMBOL 0x41A580 g_state
// SYMBOL 0x40D670 buffer_copy
// SYMBOL 0x40DB70 present_all
// SYMBOL 0x40D460 rect_set
// SYMBOL 0x40D6E0 rect_copy_buffer
// SYMBOL 0x40B990 menu_run
// SYMBOL 0x401000 script_run
// SYMBOL 0x418CC8 g_text_yesno
// SYMBOL 0x41873C g_yesno_flags
// SYMBOL 0x418CF8 g_yesno_items
// SYMBOL 0x409CB0 log_add
// SYMBOL 0x406610 mem_wire
// SYMBOL 0x406630 mem_unwire
// ?SYMBOL 0x40CA60 text_show_a
// ?SYMBOL 0x40CCE0 text_show_b
// ?SYMBOL 0x40CFF0 text_show_c
// ?SYMBOL 0x401000 opening
// ?SYMBOL 0x401120 opening2
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41A560 g_knj
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D9B0 g_dirty_rect
// SYMBOL 0x418E88 g_bgm_line
// SYMBOL 0x419108 g_bgm_title
// SYMBOL 0x4182B8 g_bgm_maker
// SYMBOL 0x418F18 g_maker_name

extern const BYTE *g_bgm_title[];

WORD script_run(WORD x, WORD y, BYTE *text, WORD col, int a, int b, int c);

extern BYTE    g_text_yesno[], g_yesno_items[], g_yesno_flags[];
void  opening(void);
void  mem_unwire(HGLOBAL h);
extern BYTE    g_bgm_line[];
extern BYTE   *g_maker_name[];
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern HGLOBAL g_knj;
void  log_add(BYTE msg);
void  present_all(RECT *r);
void  opening2(void);
void  text_show_c(WORD n);
void  text_show_b(WORD n);
extern WORD    g_msg_end;
void  buffer_copy(HGLOBAL d, HGLOBAL s);
extern short   g_bgm_maker[];
void *mem_wire(HGLOBAL h);
void  text_show_a(WORD n);
int   menu_run(BYTE *items, int n, BYTE *flags, int def, int a, int b);
void  rect_copy_buffer(HGLOBAL d, HGLOBAL s, RECT *r);

// FUNCTION 0x4093E0
void bgm_line_show(WORD n, WORD y)
{
    g_bgm_line[9] = g_fmt_fw_digits[1] + n / 10;
    g_bgm_line[11] = g_fmt_fw_digits[1] + n % 10;
    rect_set(&g_dirty_rect, 240, y, 602, y + 54);
    rect_copy_buffer(g_front_buffer, g_back_buffer, &g_dirty_rect);
    script_run(240, y, g_bgm_line, 15, 0, 0, 0);
    script_run(384, y, g_bgm_title[n], 15, 0, 0, 0);
    script_run(240, (WORD)(y + 30), g_maker_name[g_bgm_maker[n]], 15, 0, 0, 0);
    present_all(&g_dirty_rect);
}
