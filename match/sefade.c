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
extern HWAVEOUT g_wave;
extern DWORD    g_wave_vol;
void se_stop(void), wait_ticks(short n);

// FUNCTION 0x40AC70
void se_fade(void)
{
    DWORD r, l, v;
    int   i;

    if (g_se_on == 1 && g_state.se_playing == 1) {
        if (g_state.se_loops == 0) {
            waveOutGetVolume(g_wave, &g_wave_vol);
            if (g_wave_vol) {
                l = LOWORD(g_wave_vol);
                r = HIWORD(g_wave_vol);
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
            while (g_state.se_playing)
                pump_messages();
            WaitForSingleObject(g_se_sem, INFINITE);
        }
    }
}
