/* Save files, sizuku.ini, scenario text for the viewer, second start */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x418780 g_save_a
// SYMBOL 0x418784 g_save_b
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41D754 g_save_valid
// SYMBOL 0x4121B0 str_format
// SYMBOL 0x407E70 file_load
// SYMBOL 0x407F70 file_save
// SYMBOL 0x40DF80 save_encode
// SYMBOL 0x40E020 save_decode
// SYMBOL 0x406410 mem_alloc
// SYMBOL 0x406500 mem_free
// SYMBOL 0x40D170 handle_free
// SYMBOL 0x406630 mem_unwire
// SYMBOL 0x408230 pak_load
// SYMBOL 0x407B80 lzss_decode_alloc
// SYMBOL 0x40DC50 str_same
// SYMBOL 0x41DB64 g_view_no
// SYMBOL 0x41DB68 g_view_text
// ?SYMBOL 0x413DF4 g_win_title
// ?SYMBOL 0x413DF8 g_win_same
// ?SYMBOL 0x413DFC g_win_count
// ?SYMBOL 0x4188C8 g_win_other
// ?SYMBOL 0x41BB06 g_win_found
// SYMBOL 0x418840 g_ini_file
// SYMBOL 0x418844 g_ini_section
// SYMBOL 0x41884C g_ini_music
// SYMBOL 0x418850 g_ini_pcm
// SYMBOL 0x418854 g_ini_skip
// SYMBOL 0x418858 g_ini_low
// SYMBOL 0x418860 g_ini_on
// SYMBOL 0x418864 g_ini_off
// SYMBOL 0x41885C g_ini_low2
// SYMBOL 0x41D878 g_low2
extern char *g_ini_low2;
extern WORD g_low2;
// SYMBOL 0x41A4EC g_music_on
// SYMBOL 0x41D870 g_se_on
// SYMBOL 0x41D8CE g_skip_on
// SYMBOL 0x41D7F0 g_low

extern BYTE   *g_save_a, *g_save_b;
extern State   g_kept;
extern BYTE    g_save_valid, g_view_no;
extern HGLOBAL g_view_text;
extern char   *g_win_title;
extern WORD    g_win_same, g_win_count, g_win_found;
extern HWND    g_win_other;
extern char   *g_ini_file, *g_ini_section, *g_ini_music, *g_ini_pcm, *g_ini_skip, *g_ini_low, *g_ini_on, *g_ini_off;
extern WORD    g_music_on, g_se_on, g_skip_on, g_low;

void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *p, DWORD size);
void    save_encode(void *s);
short   save_decode(void *s);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     str_same(char *a, char *b, int exact);

extern int ctx_view_load_0;
// FUNCTION 0x409BF0
void view_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    if (no != g_view_no || g_view_text == 0) {
        if (g_view_text) {
            mem_unwire(g_view_text);
            mem_free(g_view_text);
            g_view_text = 0;
        }
        str_format(name, "%03d.SCN", no);
        h = pak_load(name, &size);
        p = mem_lock(h);
        g_view_text = lzss_decode_alloc(p + (((WORD *)p)[1] << 4), "VIEW MES DATA");
        mem_unlock(h);
        mem_free(h);
        g_view_no = no;
    }
}

// ?FUNCTION 0x407190
BOOL CALLBACK win_enum(HWND h, LPARAM l)
{
    char  buf[84];
    short i;
    WORD  same;

    GetWindowText(h, buf, 80);
    buf[GetWindowTextLength(h)] = 0;
    g_win_count += same = 1;
    for (i = 0; i < 4u; i++) {
        if (g_win_title[i] != buf[i]) {
            same = 0;
            break;
        }
    }
    if (same == 1) {
        g_win_same++;
        g_win_other = h;
        g_win_found = 1;
    }
    return g_win_found == 0;
}

typedef struct {
    WORD year;
    BYTE month, day, hour, minute, second, b7;
    BYTE valid;
} SaveInfo;

// FUNCTION 0x40DCD0
void save_info(short slot, SaveInfo *o)
{
    char    name[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    str_format(name, "MAX2_%02d.SAV", slot);
    h = file_load(name, &size);
    p = mem_lock(h);
    if (size == 4206 && save_decode(p)) {
        if (p[174]) {
            o->year = 0;
            o->month = 0;
            o->day = 0;
            o->hour = 0;
            o->minute = 0;
            o->second = 0;
            o->b7 = 0;
            o->valid = 0;
        } else {
            o->year = p[167] * 256 + p[166];
            o->month = p[168];
            o->day = p[169];
            o->hour = p[170];
            o->minute = p[171];
            o->second = p[172];
            o->b7 = p[173];
            o->valid = 1;
        }
    } else {
        o->year = 0;
        o->month = 0;
        o->day = 0;
        o->hour = 0;
        o->minute = 0;
        o->second = 0;
        o->b7 = 0;
        o->valid = 0;
    }
    handle_free(&h);
}

// FUNCTION 0x40DDC0
short save_read(short slot)
{
    char name[64];
    DWORD size;
    HGLOBAL h;
    BYTE *p;
    short i;
    short j;

    str_format(name, "MAX2_%02d.SAV", slot);
    h = file_load(name, &size);
    p = mem_lock(h);
    i = 0;
    g_save_valid = 0;
    memset(g_state.flags, 0, 128);
    g_state.log_count = 0;
    g_state.a57 = 0;
    g_state.a176 = 0;
    g_state.cd_no = 0xFF;
    if (size == 4206) {
        if (save_decode(p) && p[174] == 0) {
            for (j = 0; j < 4206u; j++) {
                g_save_a[j] = *(p + j);
                g_save_b[j] = g_save_a[j];
            }
            i = 1;
        }
        handle_free(&h);
        return i;
    }
}

extern int ctx_save_write_0,ctx_save_write_1,ctx_save_write_2;
// FUNCTION 0x40DEA0
void save_write(short slot)
{
    char       name[64];
    SYSTEMTIME st;
    HGLOBAL    h;
    BYTE      *p;
    short      i;

    h = mem_alloc(4206 + 15, "save tmp");
    p = mem_lock(h);
    for (i = 0; i < 4206u; i++)
        p[i] = g_save_b[i];
    GetLocalTime(&st);
    p[166] = (BYTE)st.wYear;
    p[167] = st.wYear >> 8;
    p[168] = (BYTE)st.wMonth;
    p[169] = (BYTE)st.wDay;
    p[170] = (BYTE)st.wHour;
    p[171] = (BYTE)st.wMinute;
    p[172] = (BYTE)st.wSecond;
    save_encode(p);
    str_format(name, "MAX2_%02d.SAV", slot);
    file_save(name, p, 4206);
    handle_free(&h);
}

// ?FUNCTION 0x4081D0
void flags_keep(void)
{
    BYTE a;
    int i;


    memcpy(g_state.flags + 11, g_kept.flags + 11, 30);
    a = 0;
    for (i = 0; i < 10; i++)
        g_state.flags[41 + i] = g_kept.flags[41 + i];
    for (i = 0; i < 10; i++)
        g_state.flags[51 + i] = g_kept.flags[51 + i];
    g_state.flags[69] = g_kept.flags[69];
    g_state.flags[70] = g_kept.flags[70];
    g_state.flags[85] = g_kept.flags[85];
    g_state.flags[86] = g_kept.flags[86];

}

// FUNCTION 0x409760
void ini_read(void)
{
    char buf[256];

    GetPrivateProfileString(g_ini_section, g_ini_music, g_ini_on, buf, 256, g_ini_file);
    g_music_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_pcm, g_ini_on, buf, 256, g_ini_file);
    g_se_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_skip, g_ini_on, buf, 256, g_ini_file);
    g_skip_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_low, g_ini_on, buf, 256, g_ini_file);
    g_low2 = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_low2, g_ini_off, buf, 256, g_ini_file);
    g_low = str_same(buf, g_ini_on, 0);
}

// ?FUNCTION 0x40F230
void ini_write(void)
{
    char *s;

    if (g_music_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_music, s, g_ini_file);
    if (g_se_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_pcm, s, g_ini_file);
    if (g_skip_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_skip, s, g_ini_file);
    if (g_low)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_low, s, g_ini_file);
}
