#include "match.h"
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41A548 g_size_id
extern WORD g_cd_thread, g_size_id;
extern HANDLE g_cd_sem;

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

// FUNCTION 0x40D1A0
void game_exit(char *msg)
{
    if (msg)
        MessageBox(g_hwnd, msg, "\217I\227\271\202\265\202\334\202\267", MB_ICONHAND);  /* 終了します */
    if (g_size_id == 40000)
        ChangeDisplaySettings(0, 0);
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_free();
    exit(1);
}

// FUNCTION 0x40D220
int pump_messages(void)
{
    MSG m;
    int quit = 0;

    if (PeekMessage(&m, 0, 0, 0, PM_NOREMOVE)) {
        if (m.message == WM_QUIT) {
            game_exit(0);
            quit = 1;
        } else {
            quit = 0;
            PeekMessage(&m, 0, 0, 0, PM_REMOVE);
            TranslateMessage(&m);
            DispatchMessage(&m);
            input_poll();
        }
    }
    if (!g_cd_thread) {
        WaitForSingleObject(g_cd_sem, INFINITE);
        cd_poll();
        ReleaseSemaphore(g_cd_sem, 1, 0);
    }
    return quit;
}

// FUNCTION 0x40D5C0
void screen_clear_front(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
    InvalidateRect(g_hwnd, 0, 0);
    UpdateWindow(g_hwnd);
}

// FUNCTION 0x40D620
void buffer_clear(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
}

// FUNCTION 0x40D670
void buffer_copy(HGLOBAL d, HGLOBAL s)
{
    char *dst, *src;

    dst = (char *)mem_lock(d) + 0x428;
    src = (char *)mem_lock(s) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, dst
        mov esi, src
        rep movsd
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}


// FUNCTION 0x40DB00
void mouse_move(WORD x, WORD y)
{
    POINT p;

    p.x = x;
    p.y = y;
    ClientToScreen(g_hwnd, &p);
    SetCursorPos(p.x, p.y);
    g_mouse_x = x;
    g_mouse_y = y;
}

// FUNCTION 0x407580
int lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y)
{
    char *s, *d, *bits, *head;
    int   r;

    s = mem_lock(src);
    d = mem_lock(dst);
    bits = d + 0x428;
    head = d + 0x28;
    r = lfg_decode(bits, head, s, 640, 400, x, y, 1);
    mem_unlock(dst);
    mem_unlock(src);
    return r;
}
