/* Backgrounds, and the values everything starts from */
#include "match.h"
#include "state.h"

// SYMBOL 0x4175A8 g_bg_table
// SYMBOL 0x406A90 buffer_to_raw
// SYMBOL 0x406AF0 raw_to_buffer
// SYMBOL 0x406BD0 bg_pal_load
// SYMBOL 0x41D8D0 g_pal_41D8D0
// SYMBOL 0x41D920 g_pal_41D920
// SYMBOL 0x406CA0 fx_406CA0

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D6E0 g_bg_image
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D6F0 g_pal_chr
// ?SYMBOL 0x413B60 g_pal_blank
// SYMBOL 0x41DA24 g_back_buffer
// ?SYMBOL 0x418920 g_chr_image
// ?SYMBOL 0x41BB12 g_41BB12
// ?SYMBOL 0x41BB10 g_41BB10
// ?SYMBOL 0x41BD40 g_41BD40
// ?SYMBOL 0x418958 g_418958
// ?SYMBOL 0x41895C g_41895C
// SYMBOL 0x41D744 g_mode
// ?SYMBOL 0x41BD3B g_41BD3B
// ?SYMBOL 0x41BAEC g_41BAEC
// SYMBOL 0x41A54A g_rand_used
// ?SYMBOL 0x41BDAE g_41BDAE
// SYMBOL 0x41A540 g_font
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41D752 g_msg_end

// SYMBOL 0x41D8CE g_skip_on
// SYMBOL 0x41A554 g_mem_418954

typedef struct { BYTE r, g, b, f; } Pal;
typedef struct { BYTE no, pal[3][3]; } BgEntry;

extern HGLOBAL g_bg_image, g_chr_image[8];
extern Pal     g_pal_target[16], g_pal_chr[16], g_pal_blank[16];
extern BgEntry g_bg_table[];
extern WORD    g_41BB12, g_41BB10, g_mode, g_41BAEC, g_rand_used, g_41BDAE;
extern WORD    g_skip_on, g_se_on, g_music_on, g_msg_end, g_view_w, g_view_h, g_window_w, g_window_h;
extern HGLOBAL g_41BD40, g_418958, g_41895C, g_knj, g_font, g_mem_418954, g_se_data, g_scn_text, g_scn_event;
extern BYTE    g_keys, g_keys_hit, g_pal_shown, g_41BD3B, g_save_valid;

HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    str_format(char *out, char *fmt, ...);
void    pal_copy(Pal *dst, Pal *src);
void    buffer_clear(HGLOBAL h);
void    buffer_to_raw(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer_half(HGLOBAL d, HGLOBAL s, int x);
void    bg_restore(BYTE pos);
extern Pal g_pal_41D8D0[16], g_pal_41D920[16];
void    bg_pal_load(BYTE no, Pal *d);
void    fx_406CA0(BYTE no, int flag);

extern int ctx_bg_load_0,ctx_bg_load_1,ctx_bg_load_2,ctx_bg_load_3,ctx_bg_load_4,ctx_bg_load_5,ctx_bg_load_6,ctx_bg_load_7,ctx_bg_load_8,ctx_bg_load_9,ctx_bg_load_10;
extern int ctx_bg_load_0,ctx_bg_load_1,ctx_bg_load_2,ctx_bg_load_3,ctx_bg_load_4,ctx_bg_load_5,ctx_bg_load_6,ctx_bg_load_7,ctx_bg_load_8,ctx_bg_load_9,ctx_bg_load_10,ctx_bg_load_11,ctx_bg_load_12,ctx_bg_load_13,ctx_bg_load_14,ctx_bg_load_15,ctx_bg_load_16;
// FUNCTION 0x4066E0
void bg_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    short i, old, n;

    pal_copy(g_pal_41D920, g_pal_target);
    g_state.cg_no = g_state.a56 = 0xFF;
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
    g_state.a57 = 0;
    n = g_bg_table[no].no;
    old = 0xFF;
    if (g_state.bg_no != 0xFF)
        old = g_bg_table[g_state.bg_no].no;
    g_state.bg_no = no;
    if (old == n) {
        bg_restore(0);
        bg_pal_load(no, g_pal_target);
    } else {
        if (g_bg_image)
            handle_free(&g_bg_image);
        if (n == 0) {
            bg_pal_load(no, g_pal_target);
            buffer_clear(g_back_buffer);
        } else if (no == 254) {
            for (i = 0; i < 16; i++)
                g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0xFF;
            buffer_clear(g_back_buffer);
        } else {
            str_format(name, "S%02d.LFG", n);
            h = pak_load(name, &size);
            buffer_clear(g_back_buffer);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            bg_pal_load(no, g_pal_target);
        }
        g_bg_image = mem_alloc(256000, "BACK GRP");
        buffer_to_raw(g_bg_image, g_back_buffer);
    }
    g_state.a54 = no;
    g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
    pal_copy(g_pal_chr, g_pal_target);
    pal_copy(g_pal_41D8D0, g_pal_target);
    if (g_state.flags[102]) {
        fx_406CA0(g_state.flags[102], 0);
        g_state.flags[102] = 0;
    }
}

// FUNCTION 0x406900
void bg_restore(BYTE pos)
{
    pal_copy(g_pal_target, g_pal_chr);
    if (g_bg_image) {
        switch (pos) {
        case 0:
            raw_to_buffer(g_back_buffer, g_bg_image);
            g_state.a54 = g_state.bg_no;
            g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
            g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
            break;
        case 1:
            raw_to_buffer_half(g_back_buffer, g_bg_image, 0);
            g_state.old_r = g_state.chr_r = 0xFF;
            break;
        case 2:
            raw_to_buffer_half(g_back_buffer, g_bg_image, 320);
            g_state.old_c = g_state.chr_c = 0xFF;
            break;
        case 3:
            raw_to_buffer_half(g_back_buffer, g_bg_image, 160);
            g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
            g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
            break;
        }
        pal_copy(g_pal_target, g_pal_chr);
    } else {
        buffer_clear(g_back_buffer);
    }
}
