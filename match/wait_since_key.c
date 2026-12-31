#include "match.h"

// SYMBOL 0x40D1A0 game_exit
// SYMBOL 0x40D340 input_poll
// SYMBOL 0x40A5A0 cd_poll
// SYMBOL 0x406500 mem_free
// SYMBOL 0x40CEC0 game_free
// SYMBOL 0x4133F0 exit
// SYMBOL 0x406600 mem_lock
// SYMBOL 0x406620 mem_unlock
// SYMBOL 0x41D734 g_hwnd
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41A574 g_hpal
// SYMBOL 0x41EB9E g_mem_count
// SYMBOL 0x41EBA0 g_mem_table
// SYMBOL 0x41A4FC g_mouse_x
// SYMBOL 0x41A4FE g_mouse_y
// SYMBOL 0x41D6E8 g_input_flags
// SYMBOL 0x40DB60 input_clear
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x4075F0 lfg_decode

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[20];
} MemSlot;




extern short    g_mem_count;
extern MemSlot  g_mem_table[256];
extern HPALETTE g_hpal;
extern WORD     g_mouse_x, g_mouse_y, g_input_flags;
void game_exit(char *msg);
void input_poll(void);
void cd_poll(void);
int  mem_free(HGLOBAL h);
void game_free(void);
void input_clear(void);
int  lfg_decode(char *bits, char *head, void *src, int w, int h, int x, short y, int trans);

extern int p_0,p_1,p_2,p_3,p_4,p_5,p_6,p_7,p_8,p_9,p_10,p_11,p_12,p_13,p_14,p_15,p_16,p_17,p_18,p_19,p_20,p_21,p_22,p_23,p_24,p_25;
// FUNCTION 0x40DA40
short wait_since_key(int t, short n)
{
    extern int q_1;
    short hit;


    hit = 0;
    do {
        pump_messages();
        if (g_input_flags & 0x30) {
            hit = 1;
            input_clear();
            break;
        }
        if (abs((int)GetTickCount() - t) > n * 10)
            break;
    } while (g_skip != 1);
    return hit;
}
