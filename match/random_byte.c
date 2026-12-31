/* Random byte. Shared with To Heart (LVNS3) */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7,zp8,zp9,zp10,zp11,zp12,zp13,zp14,zp15,zp16,zp17,zp18,zp19,zp20,zp21,zp22,zp23;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20,zq21,zq22,zq23,zq24,zq25,zq26;
#include "match.h"

// SYMBOL 0x41A3BC g_rand_state

extern WORD  g_rand_state;

// FUNCTION 0x40D2C0
WORD random_byte(WORD mode)
{
    WORD r;
    WORD b;
    WORD t;

    if (mode == 2) {
        r = g_rand_state;
        b = ((r & 0x8000) != 0) ^ ((r & 0x10) != 0);
        r = (r << 1) + b;
        if (b & 1)
            r &= 0xFF7F;
        else
            r |= 0x80;
    } else {
        t = (WORD)GetTickCount();
        r = t;
        if (mode == 1)
            r = g_rand_state ^ t;
    }
    g_rand_state = r;
    return ((r >> 8) ^ r) & 0xFF;
}
