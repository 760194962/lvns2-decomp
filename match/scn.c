/* Scenario loader and going back to a saved place */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41D734 g_hwnd
// SYMBOL 0x41DA28 g_can_skip
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41A568 g_cd_mode
// SYMBOL 0x41DA4E g_scn_first
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x40C010 scn_vars_init
// ?SYMBOL 0x418920 g_chr_image
// SYMBOL 0x41D6E0 g_bg_image
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x4066E0 bg_load
// SYMBOL 0x40E690 vis_load
// SYMBOL 0x40E580 cg_load
// SYMBOL 0x402B40 chr_show
// SYMBOL 0x413380 pal_save
// SYMBOL 0x406CA0 fx_406CA0
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D960 g_se_sem

extern State   g_kept;
extern WORD    g_can_skip, g_msg_end;
extern HGLOBAL g_scn_event, g_scn_text, g_chr_image[8], g_bg_image;
extern int     g_cd_mode;
extern BYTE    g_scn_first;

void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     mem_free(HGLOBAL h);
void    cd_pause_mark(void), cd_stop2(void), cd_play(BYTE n);
void    se_stop(void), se_free(void), se_load(BYTE n), se_play(WORD loops, WORD param);
void    scn_vars_init(void);
void    scn_load(BYTE no, BYTE start);
void    trans_out(short n), trans_in(short n);
void    buffer_clear(HGLOBAL h), screen_clear_front(HGLOBAL h);
void    bg_load(BYTE no), vis_load(WORD no), cg_load(WORD no);
void    chr_load(BYTE no);
short   chr_draw(BYTE pos, BYTE no);
extern WORD   g_cd_thread;
extern HANDLE g_cd_sem, g_se_sem;
void    chr_show(short pos, BYTE no);
void    fx_406CA0(BYTE no, int flag);
void    pal_save(void), pal_dim(void), state_keep_b(void), input_clear(void), wait_ticks(short n);

// FUNCTION 0x40E110
void state_return(short fade)
{
    short i;
    short j;

    g_cd_thread++;
    WaitForSingleObject(g_cd_sem, INFINITE);
    cd_pause_mark();
    ReleaseSemaphore(g_cd_sem, 1, 0);
    g_cd_thread--;
    if (fade)
        trans_out(6);
    g_cd_thread++;
    WaitForSingleObject(g_cd_sem, INFINITE);
    cd_stop2();
    ReleaseSemaphore(g_cd_sem, 1, 0);
    g_cd_thread--;
    buffer_clear(g_back_buffer);
    screen_clear_front(g_front_buffer);
    WaitForSingleObject(g_se_sem, INFINITE);
    se_stop();
    ReleaseSemaphore(g_se_sem, 1, 0);
    WaitForSingleObject(g_se_sem, INFINITE);
    se_free();
    ReleaseSemaphore(g_se_sem, 1, 0);
    handle_free(&g_bg_image);
    for (i = 0; i < 128; i++)
        g_state.flags[i] = g_kept.flags[i];
    g_state.log_count = g_kept.log_count;
    g_state.a176 = g_kept.a176;
    i = 0;
    for (; i < 2000; i++) {
        g_state.log[i].scn = g_kept.log[i].scn;
        g_state.log[i].msg = g_kept.log[i].msg;
    }
    g_state.scn_no = g_state.bg_no = g_state.a54 = 0xFF;
    scn_load(g_kept.scn_no, 0);
    g_state.a44 = g_kept.a44;
    g_cd_thread++;
    WaitForSingleObject(g_cd_sem, INFINITE);
    cd_play(g_kept.cd_no);
    ReleaseSemaphore(g_cd_sem, 1, 0);
    g_cd_thread--;
    if (g_kept.a54 != 0xFF) {
        bg_load(g_kept.bg_no);
    } else {
        g_state.bg_no = g_state.a54 = 0xFF;
        if (g_kept.a56 != 0xFF)
            vis_load(g_kept.a56);
        else if (g_kept.cg_no != 0xFF)
            cg_load(g_kept.cg_no);
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            if ((&g_kept.old_r)[i] == (BYTE)j && (&g_kept.chr_r)[i] != 0xFF)
                chr_show(i, (&g_kept.chr_r)[i]);
        }
    }
    if (g_kept.se_no != 0xFF) {
        WaitForSingleObject(g_se_sem, INFINITE);
        se_load(g_kept.se_no);
        ReleaseSemaphore(g_se_sem, 1, 0);
        if (g_kept.se_playing == 1) {
            WaitForSingleObject(g_se_sem, INFINITE);
            se_play(g_kept.se_loops, g_kept.se_param);
            ReleaseSemaphore(g_se_sem, 1, 0);
        }
    } else {
        WaitForSingleObject(g_se_sem, INFINITE);
        se_free();
        ReleaseSemaphore(g_se_sem, 1, 0);
    }
    pal_save();
    if (g_kept.a57)
        fx_406CA0(g_kept.a57, 0);
    trans_in(0);
    state_keep_b();
    input_clear();
    wait_ticks(30);
    pal_dim();
}

// FUNCTION 0x411620
void scn_load(BYTE no, BYTE start)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;
    WORD    end;
    HMENU   menu;

    if (g_state.flags[40 + (no >> 3)] & (1 << (no & 7))) {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_ENABLED);
        DrawMenuBar(g_hwnd);
        g_can_skip = 1;
    } else {
        menu = GetMenu(g_hwnd);
        EnableMenuItem(menu, 0x9C5E, MF_GRAYED | MF_DISABLED);
        DrawMenuBar(g_hwnd);
        g_skip = g_can_skip = 0;
    }
    if (g_state.scn_no != 0xFF)
        g_state.flags[40 + (g_state.scn_no >> 3)] |= 1 << (g_state.scn_no & 7);
    if (g_state.scn_no != no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        str_format(name, "%03d.SCN", no);
        h = pak_load(name, &size);
        p = mem_lock(h);
        g_scn_event = lzss_decode_alloc(p + (((WORD *)p)[0] << 4), "EVENT DATA");
        g_scn_text = lzss_decode_alloc(p + (((WORD *)p)[1] << 4), "MESSAGE DATA");
        mem_unlock(h);
        mem_free(h);
        g_state.scn_no = no;
    }
    if (start) {
        g_scn_first = 0;
        if (g_cd_mode != 1) {
            g_cd_thread++;
            WaitForSingleObject(g_cd_sem, INFINITE);
            cd_stop2();
            ReleaseSemaphore(g_cd_sem, 1, 0);
            g_cd_thread--;
        }
        g_state.a44 = ((WORD *)mem_lock(g_scn_event))[1];
        mem_unlock(g_scn_event);
        end = g_msg_end;
        scn_vars_init();
        g_state.flags[101] = 1;
        g_msg_end = end;
    }
}
