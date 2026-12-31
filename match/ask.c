/* Yes/no question, hex digits, message commands, BGM test line */
#include "match.h"
#include "state.h"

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

extern BYTE    g_text_yesno[], g_yesno_items[], g_yesno_flags[];
extern WORD    g_msg_end;
extern HGLOBAL g_knj;
extern BYTE    g_bgm_line[];
extern BYTE   *g_bgm_title[], *g_maker_name[];
extern short   g_bgm_maker[];

void  buffer_copy(HGLOBAL d, HGLOBAL s);
void  present_all(RECT *r);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_copy_buffer(HGLOBAL d, HGLOBAL s, RECT *r);
int   menu_run(BYTE *items, int n, BYTE *flags, int def, int a, int b);
BYTE *script_run(short x, short y, BYTE *text, int col, int a, int b, int c);
void  log_add(BYTE msg);
void *mem_wire(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
void  text_show_a(WORD n);
void  text_show_b(WORD n);
void  text_show_c(WORD n);
void  opening(void);
void  opening2(void);

// FUNCTION 0x40E7A0
BYTE ask_yesno(BYTE *text)
{
    short r;

    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    g_state.menu_x = 224;
    g_state.menu_y = 128;
    script_run(224, 128, text, 15, 0, 0, 0);
    script_run(g_state.menu_x, g_state.menu_y, g_text_yesno, 15, 0, 0, 0);
    present_all(&g_dirty_rect);
    g_state.menu_x = 272;
    g_state.menu_y += 8;
    r = menu_run(g_yesno_items, 2, g_yesno_flags, 1, 1, 0, 1);
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    return r == 0;
}

// ?FUNCTION 0x405E20
BYTE *parse_2hex(BYTE *s, WORD *out)
{
    WORD c, d;

    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else if (c >= 'A' && c <= 'F')
        c -= 'A' - 10;
    else if (c >= 'a' && c <= 'f')
        c -= 'a' - 10;
    else
        c = 0;
    *out = c << 4;
    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else if (c >= 'A' && c <= 'F')
        c -= 'A' - 10;
    else if (c >= 'a' && c <= 'f')
        c -= 'a' - 10;
    else
        c = 0;
    *out += c;
    return s;
}

// ?FUNCTION 0x40C8F0
BYTE *msg_command(BYTE *p)
{
    switch (*p++) {
    case 0:
        g_msg_end = 1;
        break;
    case 1:
        log_add(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_knj);
        text_show_a(*p++);
        mem_unwire(g_knj);
        mem_unwire(g_front_buffer);
        break;
    case 2:
        log_add(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_knj);
        text_show_b(*p++);
        mem_unwire(g_knj);
        mem_unwire(g_front_buffer);
        break;
    case 3:
        switch (*p++) {
        case 0:
            opening2();
            break;
        case 1:
            opening();
            break;
        }
        break;
    case 4:
        log_add(*p);
        mem_wire(g_front_buffer);
        mem_wire(g_knj);
        text_show_c(*p++);
        mem_unwire(g_knj);
        mem_unwire(g_front_buffer);
        break;
    case 5:
    case 6:
        break;
    }
    return p;
}
