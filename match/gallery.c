/* Shows every picture that any of the three save files has seen */
#include "match.h"
#include "state.h"

// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41D6E8 g_input_flags

extern WORD g_input_flags;

void    pal_black(void), pal_save(void), pal_restore(void), pal_fade_in(short n), pal_fade_out(short n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
short   save_decode(State *s);
void    buffer_clear(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    present_all(RECT *r);
void    wait_click(void);

// FUNCTION 0x409010
void gallery(void)
{
    HGLOBAL h;
    DWORD size;
    BYTE vis[10];
    int j;
    char name[32];
    register State *p;
    int i;
    BYTE hvs[10];


    pal_save();
    pal_black();
    memset(vis, 0, 10);
    memset(hvs, 0, 10);
    for (i = 0; i < 3; i++) {
        str_format(name, "MAX2_%02d.SAV", i);
        h = file_load(name, &size);
        p = mem_lock(h);
        if (size == 4206 && save_decode(p) == 1) {
            for (j = 0; j < 10; j++)
                vis[j] |= p->flags[70 + j];
            for (j = 0; j < 10; j++)
                hvs[j] |= p->flags[80 + j];
        }
        handle_free(&h);
    }
    g_input_flags = 0;
    for (i = 0; i < 80; i++) {
        if (vis[i / 8] & 1 << i % 8) {
            buffer_clear(g_front_buffer);
            str_format(name, "V%02d.LFG", i);
            h = pak_load(name, &size);
            lfg_draw(g_front_buffer, h, 0, 0);
            handle_free(&h);
            present_all(0);
            pal_fade_in(2);
            wait_click();
            if (g_input_flags & 0x10) {
                pal_fade_out(2);
                pal_restore();
                return;
            }
            pal_fade_out(2);
        }
    }
    for (i = 0; i < 80; i++) {
        if (hvs[i / 8] & 1 << i % 8) {
            buffer_clear(g_front_buffer);
            str_format(name, "H%02d.LFG", i);
            h = pak_load(name, &size);
            lfg_draw(g_front_buffer, h, 0, 0);
            handle_free(&h);
            present_all(0);
            pal_fade_in(2);
            wait_click();
            if (g_input_flags & 0x10) {
                pal_fade_out(2);
                pal_restore();
                return;
            }
            pal_fade_out(2);
        }
    }
    pal_restore();
}
