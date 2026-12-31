/* Scene transitions: 402A90 clears the picture, 408980 brings the new one in */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41DA4C g_skip
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41D748 g_front_buffer
// SYMBOL 0x41DA24 g_back_buffer
// SYMBOL 0x40FFE0 out_2
// SYMBOL 0x4103A0 out_3
// SYMBOL 0x4105B0 out_4
// SYMBOL 0x4107B0 out_5
// SYMBOL 0x410A50 out_8
// SYMBOL 0x410B80 out_9
// SYMBOL 0x410CE0 out_10
// SYMBOL 0x40FF80 scene_clear
// SYMBOL 0x410990 scene_clear_a
// SYMBOL 0x4109F0 scene_clear_b
// SYMBOL 0x410EC0 scene_clear_now
// SYMBOL 0x410F50 out_13
// SYMBOL 0x411240 out_wipe
// SYMBOL 0x4114F0 out_19
// SYMBOL 0x403D30 in_13
// SYMBOL 0x403FF0 in_wipe
// SYMBOL 0x404230 in_18
// SYMBOL 0x404510 in_19
// SYMBOL 0x402D80 trans_cut_fade
// SYMBOL 0x402DC0 in_2
// SYMBOL 0x4031A0 in_3
// SYMBOL 0x4033C0 in_4
// SYMBOL 0x403630 in_5
// SYMBOL 0x403860 trans_in_a
// SYMBOL 0x403870 trans_in_b
// SYMBOL 0x403880 in_8
// SYMBOL 0x4039B0 in_9
// SYMBOL 0x403B20 in_10
// SYMBOL 0x403CF0 trans_in_11
// SYMBOL 0x403D20 trans_in_a2
// SYMBOL 0x4132D0 pal_apply
// SYMBOL 0x40D9F0 tick_now
// SYMBOL 0x40DA00 wait_since
// SYMBOL 0x40D620 buffer_clear
// SYMBOL 0x40DB70 present_all

extern WORD g_low;

void scene_clear(void), scene_clear_a(void), scene_clear_b(void), scene_clear_now(void);
void out_2(void), out_3(void), out_4(void), out_5(void), out_8(void), out_9(void), out_10(void), out_11(void);
void in_2(void), in_3(void), in_4(void), in_5(void), in_8(void), in_9(void), in_10(void), in_11(void);
void trans_cut_fade(void), trans_in_a(void), trans_in_b(void), trans_in_11(void), trans_in_a2(void);
void out_13(void), out_wipe(short n), out_19(void), in_13(void), in_wipe(short n), in_18(void), in_19(void);
void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);

extern int ctx_trans_out_0,ctx_trans_out_1,ctx_trans_out_2,ctx_trans_out_3,ctx_trans_out_4,ctx_trans_out_5,ctx_trans_out_6,ctx_trans_out_7,ctx_trans_out_8,ctx_trans_out_9,ctx_trans_out_10,ctx_trans_out_11,ctx_trans_out_12,ctx_trans_out_13;
// FUNCTION 0x40FE30
void trans_out(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        scene_clear();
        break;
    case 0:
        scene_clear();
        break;
    case 1:
        out_2();
        break;
    case 2:
        out_3();
        break;
    case 3:
        out_4();
        break;
    case 4:
        out_5();
        break;
    case 5:
        scene_clear_a();
        break;
    case 6:
        scene_clear_b();
        break;
    case 7:
        out_8();
        break;
    case 8:
        out_9();
        break;
    case 9:
        out_10();
        break;
    case 10:
        out_11();
        break;
    case 11:
        scene_clear_now();
        break;
    case 12:
        scene_clear();
        break;
    case 13:
        out_13();
        break;
    case 14:
        out_wipe(0);
        break;
    case 15:
        out_wipe(1);
        break;
    case 16:
        out_wipe(2);
        break;
    case 17:
        out_wipe(3);
        break;
    case 18:
        scene_clear();
        break;
    case 19:
        out_19();
        break;
    }
    g_state.a54 = 0xFF;
    g_state.a56 = 0xFF;
    g_state.cg_no = 0xFF;
}

// FUNCTION 0x410E00
void out_11(void)
{
    BYTE *dst;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            add edi, i
            mov eax, 0x10101010
            mov ecx, 16000
        dot:
            stosb
            add edi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
    g_state.old_r = g_state.old_c = g_state.old_l = 0xFF;
}

extern int ctx_trans_in_0;
extern int ctx_trans_in_0,ctx_trans_in_1,ctx_trans_in_2,ctx_trans_in_3,ctx_trans_in_4,ctx_trans_in_5,ctx_trans_in_6,ctx_trans_in_7,ctx_trans_in_8,ctx_trans_in_9,ctx_trans_in_10,ctx_trans_in_11,ctx_trans_in_12,ctx_trans_in_13,ctx_trans_in_14,ctx_trans_in_15,ctx_trans_in_16;
extern int ctx_trans_in_0,ctx_trans_in_1,ctx_trans_in_2,ctx_trans_in_3,ctx_trans_in_4,ctx_trans_in_5,ctx_trans_in_6,ctx_trans_in_7,ctx_trans_in_8,ctx_trans_in_9,ctx_trans_in_10,ctx_trans_in_11,ctx_trans_in_12,ctx_trans_in_13,ctx_trans_in_14,ctx_trans_in_15,ctx_trans_in_16,ctx_trans_in_17;
// FUNCTION 0x402C80
void trans_in(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        trans_cut_fade();
        break;
    case 0:
        trans_cut_fade();
        break;
    case 1:
        in_2();
        break;
    case 2:
        in_3();
        break;
    case 3:
        in_4();
        break;
    case 4:
        in_5();
        break;
    case 5:
        trans_in_a();
        break;
    case 6:
        trans_in_b();
        break;
    case 7:
        in_8();
        break;
    case 8:
        in_9();
        break;
    case 9:
        in_10();
        break;
    case 10:
        in_11();
        break;
    case 11:
        trans_in_11();
        break;
    case 12:
        trans_in_a2();
        break;
    case 13:
        in_13();
        break;
    case 14:
        in_wipe(0);
        break;
    case 15:
        in_wipe(1);
        break;
    case 16:
        in_wipe(2);
        break;
    case 17:
        in_wipe(3);
        break;
    case 18:
        in_18();
        break;
    case 19:
        in_19();
        break;
    }
}

// FUNCTION 0x403C40
void in_11(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            add edi, i
            add esi, i
            mov ecx, 16000
        dot:
            movsb
            add edi, 15
            add esi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}
