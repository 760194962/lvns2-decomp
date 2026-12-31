/* Sine table lookup in degrees. Shared with To Heart (LVNS3) */
#include "match.h"

// SYMBOL 0x418328 g_sin

extern short g_sin[];

// FUNCTION 0x40A2D0
short sin_deg(short a)
{
    short b, r;

    if (a > 360)
        a -= (WORD)(a - 1) / (WORD)360 * 360;
    b = a;
    if (a > 180)
        b = a - 180;
    if (b > 90)
        b = 180 - b;
    r = g_sin[b * 4];
    if (a > 180)
        r = -r;
    return r;
}
