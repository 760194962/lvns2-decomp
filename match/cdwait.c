/* Wait for a track that is not repeated to end, then stop the CD */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41D87C g_cd_state
// SYMBOL 0x41DA48 g_cd_dev
// SYMBOL 0x41D8C8 g_cd_loop
// SYMBOL 0x41A568 g_cd_mode
// SYMBOL 0x41A4EC g_music_on
extern int         g_cd_state, g_cd_mode;
extern MCIDEVICEID g_cd_dev;
extern WORD        g_cd_loop, g_music_on;
void cd_stop(void), wait_ticks(short n);

// FUNCTION 0x40A950
void cd_wait(void)
{
    MCI_STATUS_PARMS st;

    if (g_cd_mode == 1) {
        if (g_cd_state == 4 && g_music_on == 1 && g_state.cd_no != 0xFF && g_cd_loop == 0) {
            for (;;) {
                st.dwCallback = (DWORD)g_hwnd;
                st.dwItem = MCI_STATUS_MODE;
                mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&st);
                if (st.dwReturn == MCI_MODE_STOP)
                    break;
                wait_ticks(60);
            }
        }
        cd_stop();
    }
}
