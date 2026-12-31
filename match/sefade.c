/* Lower the volume until the sound effect is silent, then stop it */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D960 g_se_sem
// SYMBOL 0x41D870 g_se_on
// SYMBOL 0x41A56C g_wave
// SYMBOL 0x41DB60 g_wave_vol


extern HANDLE   g_se_sem;
extern WORD     g_se_on;
extern volatile HWAVEOUT g_wave;    /* the original reads it after working out the volume */
extern DWORD    g_wave_vol;
void se_stop(void), wait_ticks(short n);

extern int ctx_se_fade_0,ctx_se_fade_1,ctx_se_fade_2,ctx_se_fade_3,ctx_se_fade_4,ctx_se_fade_5,ctx_se_fade_6,ctx_se_fade_7,ctx_se_fade_8,ctx_se_fade_9,ctx_se_fade_10,ctx_se_fade_11,ctx_se_fade_12,ctx_se_fade_13,ctx_se_fade_14,ctx_se_fade_15,ctx_se_fade_16,ctx_se_fade_17,ctx_se_fade_18,ctx_se_fade_19,ctx_se_fade_20,ctx_se_fade_21,ctx_se_fade_22,ctx_se_fade_23,ctx_se_fade_24;
// FUNCTION 0x40AC70
void se_fade(void)
{
    DWORD r;
    DWORD l;
    DWORD v;
    int i;


    if (g_se_on == 1 && g_state.se_playing == 1) {
        if (g_state.se_loops == 0) {
            waveOutGetVolume(g_wave, &g_wave_vol);
            if (g_wave_vol) {
                r = HIWORD(g_wave_vol);
                l = LOWORD(g_wave_vol);
                for (i = 31; i >= 0; i--) {
                    v = (r * i / 32 << 16) + l * i / 32;
                    waveOutSetVolume(g_wave, v);
                    wait_ticks(3);
                }
            }
            waveOutReset(g_wave);
            waveOutSetVolume(g_wave, g_wave_vol);
            se_stop();
        } else {
            ReleaseSemaphore(g_se_sem, 1, 0);
            for (;;) {
                if (!g_state.se_playing)
                    break;
                pump_messages();
            }
            WaitForSingleObject(g_se_sem, INFINITE);
        }
    }
}
