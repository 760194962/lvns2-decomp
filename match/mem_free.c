/* The table of allocated blocks. Shared with To Heart (LVNS3) */
extern int zp0,zp1,zp2,zp3,zp4,zp5,zp6,zp7;
#include <windows.h>
#include <mmsystem.h>
extern int zq0,zq1,zq2,zq3;
#include "match.h"

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[17];
} MemSlot;

extern short   g_mem_count;
extern MemSlot g_mem_table[256];

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15;
// FUNCTION 0x406500
int mem_free(HGLOBAL h)
{
    int   freed = 0;
    short i, j;

    for (i = 0; i < g_mem_count; i++) {
        if (g_mem_table[i].h == h) {
            for (; i < g_mem_count - 1; i++) {
                g_mem_table[i].h = g_mem_table[i + 1].h;
                g_mem_table[i].size = g_mem_table[i + 1].size;
                for (j = 0; j < 16; j++)
                    g_mem_table[i].tag[j] = g_mem_table[i + 1].tag[j];
            }
            g_mem_table[i].h = 0;
            g_mem_table[i].size = 0;
            for (j = 0; j < 16; j++)
                g_mem_table[i].tag[j] = ' ';
            g_mem_count--;
            break;
        }
    }
    while (GlobalUnlock(h))
        ;
    if (!GlobalFree(h))
        freed = 1;
    return freed;
}
