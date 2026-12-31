/* Sine and cosine of an angle in half degrees, times 32768 */
#include "match.h"

// SYMBOL 0x418328 g_sin
extern short g_sin[][2];

// FUNCTION 0x40A330
short sin_half(short a)
{
    short b;

    if (a > 720)
        a -= (WORD)(a - 1) / 720u * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    b = g_sin[b][0];
    if (a > 360)
        b = -b;
    return b;
}

// FUNCTION 0x40A390
short cos_half(short a)
{
    short b;

    a += 180;
    if (a > 720)
        a -= (WORD)(a - 1) / 720u * 720;
    b = a;
    if (a > 360)
        b = a - 360;
    if (b > 180)
        b = 360 - b;
    b = g_sin[b][0];
    if (a > 360)
        b = -b;
    return b;
}
