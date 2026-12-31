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

// SYMBOL 0x41A4EC g_music_on
// SYMBOL 0x40D9A0 wait_ticks


// SYMBOL 0x41A56C g_wave
// SYMBOL 0x41D800 g_wave_hdr
// SYMBOL 0x406630 mem_unwire
// ?SYMBOL 0x409BA0 chr_free
// SYMBOL 0x4121B0 str_format
// SYMBOL 0x408230 pak_load


extern int     g_cd_state, g_cd_mode;
void wait_ticks(short n);
extern WORD g_music_on;
extern MCIDEVICEID g_cd_dev;
extern WORD    g_cd_loop, g_se_on;
extern HGLOBAL g_se_data;
extern DWORD   g_se_size;
void cd_play(BYTE n);
void cd_stop(void);
void se_stop(void);
extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
void    mem_unwire(HGLOBAL h);
void    chr_free(BYTE n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21;
// FUNCTION 0x40A810
void cd_stop2(void)
{
    int i;
    extern int q_5,q_4,q_3,q_2,q_1;
    DWORD r;
    extern int q_10,q_9,q_8,q_7,q_6;
    DWORD vol;
    AUXCAPS caps;
    DWORD l;


    if (!g_cd_mode)
        return;
    if (g_cd_state == 4 && g_music_on && g_state.cd_no != 0xFF) {
        auxGetDevCaps(0, &caps, sizeof caps);
        if (caps.dwSupport & AUXCAPS_VOLUME) {
            if (caps.dwSupport & AUXCAPS_LRVOLUME) {
                auxGetVolume(0, &vol);
                r = HIWORD(vol);
                l = LOWORD(vol);
                for (i = 31; i >= 0; i--) {
                    auxSetVolume(0, ((i * r >> 5) << 16) + (i * l >> 5));
                    wait_ticks(3);
                }
                cd_stop();
                auxSetVolume(0, vol);
            } else {
                auxGetVolume(0, &vol);
                r = HIWORD(vol);
                l = LOWORD(vol);
                for (i = 31; i >= 0; i--) {
                    auxSetVolume(0, (r << 16) + (i * l >> 5));
                    wait_ticks(3);
                }
                cd_stop();
                auxSetVolume(0, vol);
            }
        } else
            cd_stop();
    } else
        cd_stop();
}
