/* Waiting. Shared with To Heart (LVNS3) */
#include "match.h"

extern WORD g_input_flags;

// FUNCTION 0x40DA00
void wait_since(DWORD t0, short n)
{
    do {
        pump_messages();
    } while (abs(GetTickCount() - t0) <= n * 10 && g_skip != 1);
}

// FUNCTION 0x40DAA0
void wait_confirm(void)
{
    g_input_flags &= ~0x60;
    while (!(g_input_flags & 0x60))
        pump_messages();
    g_input_flags &= ~0x60;
}

// FUNCTION 0x40DAD0
void wait_click(void)
{
    g_input_flags &= ~0x70;
    while (!(g_input_flags & 0x70))
        pump_messages();
}
