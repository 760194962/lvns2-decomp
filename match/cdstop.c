/* Stop the CD. Shared with To Heart (LVNS3) */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D892 g_cd_previous

extern MCIDEVICEID g_cd_dev;
extern BYTE g_cd_previous;
extern HWND g_hwnd;
extern int g_cd_mode;
extern int g_cd_state;
extern WORD g_music_on;

// FUNCTION 0x40A780
void cd_stop(void)
{
    MCI_GENERIC_PARMS gp;

    if (g_cd_mode) {
        if (g_cd_state == 4 && g_music_on) {
            gp.dwCallback = (DWORD)g_hwnd;
            mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
            g_cd_mode = 0;
            g_cd_previous = g_state.cd_no;
            g_state.cd_no = 0xFF;
        } else {
            g_cd_mode = 0;
            g_cd_previous = g_state.cd_no;
            g_state.cd_no = 0xFF;
        }
    }
}
