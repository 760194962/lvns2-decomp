/* The screen shakes, with sound effect 3 unless another one is playing */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x418300 g_quake
// SYMBOL 0x41D740 g_lock
// SYMBOL 0x41DA38 g_lock_bits
// SYMBOL 0x41D960 g_se_sem
typedef struct { short x, y; } Shift;


#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }


extern Shift  g_quake[7];
extern BYTE  *g_lock, *g_lock_bits;
extern HANDLE g_se_sem;
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
DWORD   tick_now(void);
void    wait_since(DWORD t, short n);
void    present_all(RECT *r);
void    se_load(BYTE no), se_play(WORD loops, WORD param), se_free(void), se_fade(void);

// FUNCTION 0x409D30
void quake(void)
{
    BYTE old;
    HGLOBAL h;
    BYTE *save;
    int i;
    DWORD t;
    int x;
    int y;
    int off;


    g_lock = mem_lock(g_front_buffer);
    g_lock_bits = g_lock + 0x428;
    h = mem_alloc(0x3E800, "quake buf");
    save = mem_lock(h);
    old = 0xFF;
    if (g_state.se_playing == 0) {
        old = g_state.se_no;
        SE(se_load(3));
        SE(se_play(1, 0));
    }
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, save
        mov esi, g_lock_bits
        rep movsd
        popad
        popfd
    }
    for (i = 0; i < 7; i++) {
        t = tick_now();
        x = g_quake[i].x;
        y = g_quake[i].y;
        off = y * 640 + x;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 64000
        mov edi, g_lock_bits
        mov esi, save
        mov eax, off
        cmp eax, 0
        jl L1
        add esi, eax
        shr eax, 2
        sub ecx, eax
        jmp L2
    L1:
        neg eax
        add edi, eax
        shr eax, 2
        sub ecx, eax
    L2:
        rep movsd
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 400
        mov edx, x
        cmp edx, 0
        je L4
        jl L3
        add edi, 624
    L3:
        stosd
        stosd
        stosd
        stosd
        add edi, 624
        loop L3
    L4:
        xor eax, eax
        mov edi, g_lock_bits
        mov ecx, 2560
        mov edx, y
        cmp edx, 0
        je L6
        jl L5
        add edi, 245760
    L5:
        rep stosd
    L6:
        popad
        popfd
    }
        present_all(0);
        wait_since(t, 4);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(h);
    mem_free(h);
    if (g_state.se_no != 0xFF) {
        SE(se_fade());
        SE(se_free());
    }
    if (old != 0xFF)
        SE(se_load(old));
}
