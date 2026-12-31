/* The table of allocated blocks. Shared with To Heart (LVNS3) */
#include "match.h"

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[17];
} MemSlot;
extern short   g_mem_count;
extern MemSlot g_mem_table[256];

// FUNCTION 0x4063B0
int mem_init(void)
{
    short i;

    g_mem_count = 0;
    for (i = 0; i < 256; i++) {
        g_mem_table[i].h = 0;
        g_mem_table[i].size = 0;
        memset(g_mem_table[i].tag, ' ', 16);
        g_mem_table[i].tag[16] = 0;
    }
    return 1;
}

// FUNCTION 0x406640
void *mem_lock_once(HGLOBAL h)
{
    void *p;

    p = GlobalLock(h);
    if (!GlobalUnlock(h))
        p = GlobalLock(h);
    return p;
}
