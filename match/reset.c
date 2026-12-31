/* The values everything starts from */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D6E0 g_bg_image
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D6F0 g_pal_chr
// ?SYMBOL 0x413B60 g_pal_blank
// ?SYMBOL 0x414710 g_bg_table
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

// SYMBOL 0x41DA30 g_window_w
// SYMBOL 0x41D766 g_41D766
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D910 g_41D910
// SYMBOL 0x41D764 g_41D764
// SYMBOL 0x41A558 g_41A558
// SYMBOL 0x41D8CD g_41D8CD
// SYMBOL 0x41A55C g_41A55C
// SYMBOL 0x41D73C g_41D73C
// SYMBOL 0x41DA34 g_41DA34
// SYMBOL 0x41B5F0 g_keep_b
// SYMBOL 0x4187A8 g_pal_def_a
// SYMBOL 0x4187E8 g_pal_def_b
// SYMBOL 0x41D920 g_pal_41D920
// SYMBOL 0x41A500 g_pal_41A500
extern WORD    g_41D766, g_cd_thread, g_41D764, g_41D73C, g_41DA34;
extern HGLOBAL g_41D910, g_41A558, g_41A55C;
extern BYTE    g_41D8CD;
extern State   g_keep_b;
extern Pal     g_pal_def_a[16], g_pal_def_b[16], g_pal_41D920[16], g_pal_41A500[16];

// FUNCTION 0x40CF30
void state_reset(void)
{
    int i;

    g_41D766 = 1;
    g_cd_thread = 0;
    g_skip_on = 0;
    g_se_on = 1;
    g_music_on = 1;
    g_msg_end = 0;
    g_view_w = 640;
    g_window_w = 640;
    g_41D764 = 0;
    g_view_h = 400;
    g_keys_hit = 0;
    g_window_h = 400;
    g_keys = 0;
    g_mode = 0;
    g_41D910 = 0;
    g_skip = 0;
    g_41A558 = 0;
    g_41D73C = 0;
    g_pal_shown = 0;
    g_rand_used = 0;
    g_41D8CD = 0;
    g_41DA34 = 3;
    g_41A55C = 0;
    g_bg_image = 0;
    g_knj = 0;
    g_font = 0;
    g_mem_418954 = 0;
    g_se_data = 0;
    g_scn_text = 0;
    g_scn_event = 0;
    g_state.cg_no = 0xFF;
    g_state.a56 = 0xFF;
    g_state.bg_no = 0xFF;
    g_state.a54 = 0xFF;
    g_state.chr_l = 0xFF;
    g_state.chr_c = 0xFF;
    g_state.chr_r = 0xFF;
    g_state.old_l = 0xFF;
    g_state.old_c = 0xFF;
    g_state.old_r = 0xFF;
    g_state.a176 = 0;
    g_state.log_count = 0;
    g_save_valid = 0;
    g_state.se_no = 0xFF;
    g_state.se_playing = 0;
    memset(g_state.flags, 0, 128);
    memset(g_keep_b.flags, 0, 128);
    for (i = 0; i < 16; i++) {
        g_pal_def_a[i].r = g_pal_def_a[i].r * 255 / 15;
        g_pal_def_a[i].g = g_pal_def_a[i].g * 255 / 15;
        g_pal_def_a[i].b = g_pal_def_a[i].b * 255 / 15;
        g_pal_def_b[i].r = g_pal_def_b[i].r * 255 / 15;
        g_pal_def_b[i].g = g_pal_def_b[i].g * 255 / 15;
        g_pal_def_b[i].b = g_pal_def_b[i].b * 255 / 15;
    }
    pal_copy(g_pal_chr, g_pal_target);
    pal_copy(g_pal_41D920, g_pal_target);
    pal_copy(g_pal_41A500, g_pal_target);
}
