#include "match.h"


// SYMBOL 0x4121B0 str_format
// SYMBOL 0x40D1A0 game_exit
// SYMBOL 0x406500 mem_free
// SYMBOL 0x41EB9E g_mem_count
// SYMBOL 0x41EBA0 g_mem_table

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[17];
} MemSlot;

extern short   g_mem_count;
extern MemSlot g_mem_table[256];

int  str_format(char *buf, char *fmt, ...);
void game_exit(char *msg);

extern int ctx_mem_alloc_0,ctx_mem_alloc_1,ctx_mem_alloc_2,ctx_mem_alloc_3,ctx_mem_alloc_4;
// FUNCTION 0x406410
HGLOBAL mem_alloc(DWORD size, char *tag)
{
    char buf[80]; HGLOBAL h; short i; int more;

    if (g_mem_count >= 256) {
        str_format(buf, "\203n\203\223\203h\203\213\203I\201[\203o\201[\202\305\202\267");  /* ハンドルオーバーです */
        game_exit(buf);
        return 0;
    }
    h = GlobalAlloc(0x2002, size);
    g_mem_table[g_mem_count].h = h;
    g_mem_table[g_mem_count].size = size;
    more = 1;
    for (i = 0; i < 16; i++) {
        if (more == 1 && tag[i] != 0) {
            g_mem_table[g_mem_count].tag[i] = tag[i];
        } else {
            g_mem_table[g_mem_count].tag[i] = ' ';
            more = 0;
        }
    }
    g_mem_count++;
    if (!h) {
        str_format(buf, "\203\201\203\202\203\212\225s\221\253\202\305\202\267");  /* メモリ不足です */
        game_exit(buf);
        return 0;
    }
    return h;
}

extern int ctx_mem_free_all_0,ctx_mem_free_all_1,ctx_mem_free_all_2;
// FUNCTION 0x406670
int mem_free_all(void)
{
    short i, j;

    for (i = 0; i < (int)g_mem_count; i++) {
        mem_free(g_mem_table[i].h);
        g_mem_table[i].h = 0;
        g_mem_table[i].size = 0;
        for (j = 0; j < 16; j++)
            g_mem_table[i].tag[j] = ' ';
    }
    return 1;
}
