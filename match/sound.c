#include "match.h"
#include "state.h"

// SYMBOL 0x40A780 cd_stop
// SYMBOL 0x40D170 handle_free
// SYMBOL 0x40D220 pump_messages
// SYMBOL 0x41D734 g_hwnd
// SYMBOL 0x41D87C g_cd_state
// SYMBOL 0x41DA48 g_cd_dev
// SYMBOL 0x41D8C8 g_cd_loop
// SYMBOL 0x41A568 g_cd_mode
// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D730 g_se_data
// SYMBOL 0x41D74C g_se_size
// SYMBOL 0x41D870 g_se_on
// SYMBOL 0x40A640 cd_play
// SYMBOL 0x40AB40 se_stop

extern int     g_cd_state, g_cd_mode;
void wait_ticks(short n);
extern WORD g_music_on;
// SYMBOL 0x41A4EC g_music_on
// SYMBOL 0x40D9A0 wait_ticks
extern MCIDEVICEID g_cd_dev;
extern WORD    g_cd_loop, g_se_on;
extern HGLOBAL g_se_data;
extern DWORD   g_se_size;

void cd_play(BYTE n);
void cd_stop(void);
void se_stop(void);

// SYMBOL 0x41A56C g_wave
// SYMBOL 0x41D800 g_wave_hdr
// SYMBOL 0x406630 mem_unwire
// ?SYMBOL 0x409BA0 chr_free
// SYMBOL 0x4121B0 str_format
// SYMBOL 0x408230 pak_load
extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
void    mem_unwire(HGLOBAL h);
void    chr_free(BYTE n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);

// FUNCTION 0x40A760
void cd_play_once(BYTE n)
{
    cd_play(n);
    g_cd_loop = 0;
}

// FUNCTION 0x40A800
void cd_pause_mark(void)
{
    g_cd_mode = 2;
}


// FUNCTION 0x40AC10
void se_free(void)
{
    if (g_state.se_playing)
        se_stop();
    if (g_se_data) {
        handle_free(&g_se_data);
        g_se_size = 0;
    }
    g_state.se_playing = 0;
    g_state.se_no = 0xFF;
}

// ?FUNCTION 0x404B00
void nop_404b00(void)
{
}

// ?FUNCTION 0x404B10
void nop_404b10(void)
{
}

// ?FUNCTION 0x404B20
void se_wait(void)
{
    if (g_se_on == 1) {
        if (g_state.se_loops == 0) {
            se_stop();
            return;
        }
        while (g_state.se_playing != 0)
            pump_messages();
        return;
    } else {
        se_stop();
    }
}

// FUNCTION 0x40AB40
void se_stop(void)
{
    if (g_state.se_playing) {
        if (g_se_on == 1) {
            waveOutReset(g_wave);
            waveOutUnprepareHeader(g_wave, &g_wave_hdr, sizeof g_wave_hdr);
            waveOutClose(g_wave);
            mem_unwire(g_se_data);
        }
        g_state.se_playing = 0;
    }
}

// FUNCTION 0x40ABA0
void se_load(BYTE n)
{
    char name[64];

    if (g_state.se_playing)
        se_stop();
    if (g_state.se_no != 0xFF)
        se_free();
    g_state.se_no = n;
    str_format(name, "KZ_VD%02d.P16", n);
    g_se_data = pak_load(name, &g_se_size);
    g_se_size &= ~1;
}

// FUNCTION 0x40AC50
void se_nop_a(BYTE n)
{
}

// FUNCTION 0x40AC60
void se_nop_b(WORD n)
{
}
