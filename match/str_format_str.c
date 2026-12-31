/* str_format: the game's own sprintf (Shift-JIS, half-width kana, full-width digits); the rest is in format.c. Shared with To Heart (LVNS3) */
#include <windows.h>
#include <mmsystem.h>
#include "match.h"

// SYMBOL 0x4194C8 g_fmt_kana_mode
// SYMBOL 0x4194D0 g_hira_table
// SYMBOL 0x419558 g_kata_table

// SYMBOL 0x4194C8 g_fmt_kana_mode
// SYMBOL 0x4194D0 g_hira_table
// SYMBOL 0x419558 g_kata_table

#define KANA(c) ((c) >= 0xA0 && (c) <= 0xDF)
#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

extern BYTE *g_fmt_va;
extern BYTE g_hira_table[];
extern short g_fmt_in_pos;
extern short g_fmt_out_pos;
extern BYTE g_kata_table[];
extern short g_fmt_kana_mode;
void  str_format_spec(char *out, char *fmt);
short str_format_len(char *s);
void  str_format_str(char *out, char *s, int width, short flags);

// FUNCTION 0x4125B0
void str_format_str(char *out, char *s, int width, short flags)
{
    short start;
    short len;
    short c;
    short i;

    start = g_fmt_out_pos;
    len = str_format_len(s);
    if (!(flags & 2)) {
        for (i = len; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
    }
    while ((c = (BYTE)*s++) != 0) {
        if (c < 0x80) {
            out[g_fmt_out_pos++] = (char)c;
        } else if (KANA(c)) {
            if (g_fmt_kana_mode == 0) {
                out[g_fmt_out_pos++] = (char)c;
            } else {
                c = (c - 0xA0) * 2;
                if (g_fmt_kana_mode == 1)
                    c = *(short *)(g_kata_table + c);
                else
                    c = *(short *)(g_hira_table + c);
                PUT_WORD(c)
            }
        } else {
            out[g_fmt_out_pos++] = (char)c;
            out[g_fmt_out_pos++] = *s++;
        }
        if (width > 0 && g_fmt_out_pos - start >= width)
            break;
    }
    if (flags & 2) {
        for (i = len; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
    }
}
