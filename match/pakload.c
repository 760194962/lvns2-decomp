/* Files out of MAX_DATA.PAK, and the LEAFCODE picture decoder */
#include "match.h"

// SYMBOL 0x406410 mem_alloc
// SYMBOL 0x406500 mem_free
// SYMBOL 0x41A540 g_font
// SYMBOL 0x41A378 g_lfg_width
// SYMBOL 0x41A37C g_lfg_dst_h
// SYMBOL 0x41A38C g_lfg_left
// SYMBOL 0x41A390 g_lfg_column
// SYMBOL 0x41A394 g_lfg_height
// SYMBOL 0x41A398 g_lfg_ring_pos
// SYMBOL 0x41A3AC g_lfg_dst
// SYMBOL 0x41A3B0 g_lfg_src
// SYMBOL 0x41A3A4 g_lfg_trans
// SYMBOL 0x418178 g_pak_key
// SYMBOL 0x4189E8 g_lfg_nibbles
// SYMBOL 0x41DB70 g_lz_ring
// SYMBOL 0x418868 g_pak_name
// SYMBOL 0x41DA60 g_ini_value
// SYMBOL 0x4121B0 str_format
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41A3A8 g_lfg_cols
// SYMBOL 0x41A3B4 g_lfg_pitch
// SYMBOL 0x41A3B8 g_lfg_rows
// SYMBOL 0x40D460 rect_set
// SYMBOL 0x41D750 g_pak_count
// SYMBOL 0x408010 file_size
// SYMBOL 0x40D1A0 game_exit
// SYMBOL 0x406600 mem_lock
// SYMBOL 0x406620 mem_unlock

#define RING_SIZE 4113

typedef struct { BYTE r, g, b, f; } Pal;

typedef struct {            /* LEAFCODE picture */
    char  magic[8];
    BYTE  palette[24];
    short x0, y0, x1, y1;
    char  mode;
    BYTE  trans;
    BYTE  pad[2];
    int   size;
} LfgHeader;

typedef struct {
    char  name[12];
    DWORD offset, size, next;
} PakEntry;

#define ERR_OPEN    "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC   "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */
#define ERR_MISSING "\203t\203@\203C\203\213\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361[PACK] : %s"  /* ファイルが見つかりません[PACK] : %s */
#define ERR_DATA    "\203f\201[\203^\210\331\217\355\202\305\202\267"  /* データ異常です */
#define ERR_MODE "\224\361\221\316\211\236\202\314\203o\201[\203W\203\207\203\223\202\305\202\267"  /* 非対応のバージョンです */



HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
extern HGLOBAL g_font;
extern int     g_lfg_width, g_lfg_dst_h, g_lfg_left, g_lfg_column, g_lfg_height, g_lfg_ring_pos;
extern BYTE   *g_lfg_dst, *g_lfg_src, g_lfg_trans;
extern BYTE    g_pak_key[], g_lfg_nibbles[], g_lz_ring[RING_SIZE];
extern char    g_pak_name[], g_ini_value[], g_lfg_magic[];
void    str_format(char *out, char *fmt, ...);
extern Pal     g_pal_target[16];
extern int     g_lfg_cols, g_lfg_pitch, g_lfg_rows;
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
extern WORD    g_pak_count;
int     file_size(HFILE f);
void    game_exit(char *msg);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26,p_27,p_28,p_29,p_30,p_31,p_32,p_33,p_34,p_35,p_36,p_37,p_38,p_39,p_40,p_41,p_42,p_43,p_44,p_45,p_46,p_47;
// FUNCTION 0x408230
HGLOBAL pak_load(char *name, DWORD *size)
{
    extern int q_2,q_1;
    int n;
    short i;
    short no;
    BYTE *p;
    short found;
    extern int q_4,q_3;
    PakEntry *entry;
    extern int q_6,q_5;
    int same;
    extern int q_8,q_7;
    HFILE f;
    extern int q_10,q_9;
    HGLOBAL h;
    char c;
    char buf[80];
    char path[256];
    OFSTRUCT of;
    short j;
    extern int q_11;
    int k;


    str_format(path, "%s\\%s", g_ini_value, name);
    f = OpenFile(path, &of, OF_READ);
    if (f != HFILE_ERROR) {
        n = file_size(f);
        h = mem_alloc(n, name);
        if (!h) {
            _lclose(f);
            str_format(buf, ERR_ALLOC, name);
            game_exit(buf);
            return 0;
        }
        p = mem_lock(h);
        _lread(f, p, n);
        _lclose(f);
        mem_unlock(h);
    } else {
        entry = mem_lock(g_font);
        {
        char      key[11];
        for (i = 0; i < 11; i++)
            key[i] = ' ';
        i = 0;
        for (j = 0; j < 11; j++) {
            c = name[i++];
            if (c != '.') {
                if (c >= 'a' && c <= 'z')
                    c -= 'a' - 'A';
                key[j] = c;
            } else {
                j = 7;
            }
        }
        found = -1;
        for (no = 0; no < g_pak_count; no++) {
            same = 1;
            for (i = 0; i < 11; i++) {
                if (entry[no].name[i] != key[i]) {
                    same = 0;
                    break;
                }
            }
            if (same == 1) {
                found = no;
                break;
            }
        }
        }
        if (found == -1) {
            mem_unlock(g_font);
            str_format(buf, ERR_MISSING, name);
            game_exit(buf);
            return 0;
        }
        {
        int offset;

        entry += found;
        offset = entry->offset;
        n = entry->size;
        str_format(buf, "pk:%s", name);
        h = mem_alloc(n, buf);
        if (!h) {
            mem_unlock(g_font);
            str_format(buf, ERR_ALLOC, name);
            game_exit(buf);
            return 0;
        }
        p = mem_lock(h);
        str_format(path, "%s\\%s", g_ini_value, g_pak_name);
        f = OpenFile(path, &of, OF_READ);
        if (f == HFILE_ERROR) {
            mem_unlock(h);
            mem_free(h);
            mem_unlock(g_font);
            str_format(buf, ERR_OPEN, g_pak_name);
            game_exit(buf);
            return 0;
        }
        _llseek(f, offset, 0);
        _lread(f, p, n);
        _lclose(f);
        }
        for (k = 0; k < n; k++)
            p[k] -= g_pak_key[k % 11];
        mem_unlock(h);
        mem_unlock(g_font);
    }
    *size = n;
    return h;
}
