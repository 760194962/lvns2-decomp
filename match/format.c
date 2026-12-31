/* The two inner parts of str_format; the rest is shared with LVNS3 */
#include "match.h"

// SYMBOL 0x419170 g_fmt_fw_digits
// SYMBOL 0x4195E0 g_fmt_ascii_digits
// SYMBOL 0x41A3C0 g_fmt_digits
// SYMBOL 0x41A3D0 g_fmt_va
// SYMBOL 0x41A3CC g_fmt_out_pos
// SYMBOL 0x41A3D4 g_fmt_in_pos

extern BYTE *g_fmt_va;
extern BYTE g_fmt_ascii_digits[];
extern char g_fmt_digits[];
extern WORD g_fmt_fw_digits[];
extern short g_fmt_in_pos;
extern short g_fmt_out_pos;

void  str_format_spec(char *out, char *fmt);
void  str_format_str(char *out, char *s, int width, short flags);
void  str_format_int(char *out, short count, int width, short flags);

#define PUT_WORD(w)                         \
    *(WORD *)(out + g_fmt_out_pos) = (w);   \
    g_fmt_out_pos += 2;

extern int ctx_str_format_spec_0,ctx_str_format_spec_1,ctx_str_format_spec_2,ctx_str_format_spec_3,ctx_str_format_spec_4,ctx_str_format_spec_5,ctx_str_format_spec_6,ctx_str_format_spec_7,ctx_str_format_spec_8,ctx_str_format_spec_9,ctx_str_format_spec_10,ctx_str_format_spec_11,ctx_str_format_spec_12,ctx_str_format_spec_13,ctx_str_format_spec_14,ctx_str_format_spec_15,ctx_str_format_spec_16,ctx_str_format_spec_17,ctx_str_format_spec_18;
// FUNCTION 0x412360
void str_format_spec(char *out, char *fmt)
{
    short flags;
    short count;
    short c;
    short base;
    int width;


    flags = 0;
    width = -1;
    for (;;) {
        c = (BYTE)fmt[g_fmt_in_pos++];
        if (c > 0x60)
            c -= 0x20;
        if (c == 'C') {
            out[g_fmt_out_pos++] = *g_fmt_va;
            g_fmt_va += 4;
            return;
        }
        if (c == 'S') {
            str_format_str(out, *(char **)g_fmt_va, width, flags);
            g_fmt_va += 4;
            return;
        }
        if (c == '!') {
            flags |= 1;
        } else if (c == '-') {
            flags |= 2;
        } else if (c == 'L') {
            flags |= 4;
        } else if (c >= '0' && c <= '9') {
            if (c == '0')
                flags |= 8;
            width = c - '0';
            for (;;) {
                c = (BYTE)fmt[g_fmt_in_pos++];
                if (c < '0' || c > '9')
                    break;
                width = width * 10 + c - '0';
            }
            g_fmt_in_pos--;
        } else if (c == 'D' || c == 'X') {
            base = c == 'D' ? 10 : 16;
            flags |= 4;
            if (flags & 4) {
                DWORD n, q;

                n = *(DWORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - (int)q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 4;
            } else {
                WORD n, q;

                n = *(WORD *)g_fmt_va;
                count = 0;
                for (;;) {
                    q = n / base;
                    g_fmt_digits[count++] = (char)(n - q * base);
                    if (q == 0)
                        break;
                    n = q;
                }
                str_format_int(out, count, width, flags);
                g_fmt_va += 2;
            }
            return;
        }
    }
}

// FUNCTION 0x412710
void str_format_int(char *out, short count, int width, short flags)
{
    short i, c;

    if (width != -1 && count > width) {
        if (flags & 1) {
            for (i = 0; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[16])
            }
        } else {
            for (i = 0; i < width; i++)
                out[g_fmt_out_pos++] = '-';
        }
        return;
    }
    if (!(flags & 2)) {
        c = (flags & 8) ? 0 : 17;
        if (flags & 1) {
            for (i = count; i < width; i++) {
                PUT_WORD(g_fmt_fw_digits[c])
            }
        } else {
            c = g_fmt_ascii_digits[c];
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = (char)c;
        }
    }
    for (i = count - 1; i >= 0; i--) {
        c = g_fmt_digits[i];
        if (flags & 1) {
            PUT_WORD(g_fmt_fw_digits[c])
        } else {
            out[g_fmt_out_pos++] = g_fmt_ascii_digits[c];
        }
    }
    if (flags & 2) {
        for (i = count; i < width; i++)
            out[g_fmt_out_pos++] = ' ';
        if (flags & 1) {
            for (i = count; i < width; i++)
                out[g_fmt_out_pos++] = ' ';
        }
    }
}
