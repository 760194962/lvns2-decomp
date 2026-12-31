/* Shared with To Heart (LVNS3) */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3,zq4,zq5,zq6,zq7,zq8,zq9,zq10,zq11,zq12,zq13,zq14,zq15,zq16,zq17,zq18,zq19,zq20;
#include "match.h"

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25,p_26;
// FUNCTION 0x408010
int file_size(HFILE f)
{
    int pos;
    int end;


    pos = _llseek(f, 0, 1);
    end = _llseek(f, 0, 2);
    _llseek(f, pos, 0);
    return end;
}

/* Called by one command of event_run; empty in the original */
// FUNCTION 0x409D20
void nop_409D20(void)
{
}
