/* One colour of the opening's palette, brighter by the step of a frame */
#include "match.h"

// SYMBOL 0x418290 g_pal_step


extern short g_pal_step[5][3];

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15;
// FUNCTION 0x408D70
void pal_step(BYTE *c, short n)
{
    extern int q_1;
    int i;


    if (n < 0) {
        c[0] = c[1] = c[2] = 0xFF;
    } else {
        i = (short)(n / 5);
        if (i < 5) {
            c[0] += g_pal_step[i][0];
            c[1] += g_pal_step[i][1];
            c[2] += g_pal_step[i][2];
        }
    }
}
