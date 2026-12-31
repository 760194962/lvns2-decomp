/* Types a message, obeying the commands inside it. The codes are nearly those of To Heart's messages. */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41D8CE g_skip_on
// SYMBOL 0x41DA28 g_can_skip
// SYMBOL 0x41DA34 g_text_speed
// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
// SYMBOL 0x41D960 g_se_sem
// SYMBOL 0x41A568 g_cd_mode

typedef struct { BYTE r, g, b, f; } Pal;



#define LOW(w) ((BYTE)(w))
#define CD(call) { g_cd_thread++; WaitForSingleObject(g_cd_sem, INFINITE); call; ReleaseSemaphore(g_cd_sem, 1, 0); g_cd_thread--; }
#define SE(call) { WaitForSingleObject(g_se_sem, INFINITE); call; ReleaseSemaphore(g_se_sem, 1, 0); }


extern State   g_kept;
extern HGLOBAL g_scn_text;
extern WORD    g_msg_end, g_input_flags, g_low, g_skip_on, g_can_skip, g_cd_thread;
extern BYTE    g_pal_shown, g_text_speed;
extern int     g_cd_mode;
extern HANDLE  g_cd_sem, g_se_sem;
extern Pal     g_pal_target[16];
void *mem_lock_once(HGLOBAL h);
void  wait_ticks(short n), wait_confirm(void), input_clear(void);
void  present_all(RECT *r);
void  state_keep_b(void);
void  bg_load(BYTE no), bg_restore(BYTE n), bg_free(void), bg_fill(WORD col);
void  trans_out(short n), trans_in(short n), trans_cut(void);
void  trans_half(BYTE n), trans_lines(void), trans_lines_half(BYTE n);
void  trans_a(void), trans_a_half(BYTE n), trans_b(void), trans_b_half(BYTE n);
void  cg_load(WORD no), vis_load(WORD no);
void  chr_show(BYTE pos, WORD no);
void  fx_406CA0(BYTE no, BYTE flag);
void  pal_apply(void), pal_black(void), pal_save(void), pal_restore(void), pal_undim(void), pal_dim(void), pal_dim_in(short n), fade_out(short n);
void  pal_fade_out(short n), pal_fade_in(short n), pal_white_out(short n), pal_white_in(short n);
void  pal_copy(Pal *dst, Pal *src);
void  cd_play(BYTE n), cd_pause_mark(void), cd_stop(void), cd_stop2(void), cd_wait(void);
void  se_load(BYTE no), se_free(void), se_play(WORD loops, WORD param), se_stop(void), se_fade(void);
void  se_nop_a(BYTE n), se_nop_b(WORD n);
void  quake(void), claw_1(void), claw_2(void), blood(void);
void  glyph_draw(short x, short y, short no, WORD col, WORD shadow);
void  msg_redraw(BYTE *end);
short wait_icon(short x, short y, short glyph, WORD col, WORD shadow, int allow);

extern int p_0,p_1;
// FUNCTION 0x401000
BYTE *script_run(WORD left, WORD top, BYTE *p, WORD col, WORD shadow, int type, int scenario)
{
    WORD v2;
    WORD wrapped;
    BYTE typing;
    WORD v1;
    BYTE speed;
    Pal save[16];
    WORD c;
    WORD v4;
    BYTE *mes;
    WORD v3;
    BYTE no_skip;
    short i;


    input_clear();
    if (scenario) {
        mes = (BYTE *)mem_lock_once(g_scn_text);
        g_kept.text_off = g_state.text_off = p - mes;
        g_kept.menu_x = left;
        g_kept.menu_y = top;
        g_kept.col = col;
        g_kept.shadow = shadow;
        state_keep_b();
    }
    speed = g_text_speed;
    g_state.menu_x = left;
    typing = 1;
    no_skip = 0;
    g_state.menu_y = top;
    g_state.col = col;
    g_state.shadow = shadow;
    while (1) {
        if (g_skip != 1) {
            if (!no_skip && speed && (g_input_flags & 0x30)) {
                typing = 0;
                input_clear();
            }
            if (g_low == 1)
                typing = 0;
        }
        c = *p++;
        if (c == 0xAF)
            break;
        if (c >= 0x20) {
            switch (LOW(c)) {
            case 0x26:
                wait_confirm();
                break;
            case 0x30:
                bg_load(*p++);
                break;
            case 0x31:
                bg_restore(*p++);
                break;
            case 0x32:
                bg_free();
                break;
            case 0x33:
                bg_fill(*p++);
                break;
            case 0x34:
                trans_out(*p++);
                break;
            case 0x35:
                cg_load(*p++);
                break;
            case 0x36:
                vis_load(*p++);
                break;
            case 0x37: {
                WORD a, b;

                a = *p++;
                b = *p++;
                chr_show(a, b);
                break;
            }
            case 0x38: {
                WORD a, b;

                a = *p++;
                b = *p++;
                switch (a) {
                case 0:
                    if (b == 0)
                        trans_cut();
                    else
                        trans_half(b - 1);
                    break;
                case 1:
                    if (b == 0)
                        trans_lines();
                    else
                        trans_lines_half(b - 1);
                    break;
                case 2:
                    if (b == 0)
                        trans_a();
                    else
                        trans_a_half(b - 1);
                    break;
                case 3:
                    if (b == 0)
                        trans_b();
                    else
                        trans_b_half(b - 1);
                    break;
                }
                break;
            }
            case 0x39:
                trans_in(*p++);
                break;
            case 0x3A:
                present_all(&g_dirty_rect);
                fx_406CA0(*p++, 1);
                break;
            case 0x3B:
                g_state.flags[102] = *p++;
                break;
            case 0x3C:
                fx_406CA0(*p++, 0);
                break;
            case 0x4B:
                g_state.flags[p[0]] = p[1];
                p += 2;
                break;
            case 0x4C:
                g_state.flags[p[0]] += p[1];
                p += 2;
                break;
            case 0x60:
                pal_apply();
                break;
            case 0x61:
                pal_black();
                break;
            case 0x62:
                pal_fade_out(*p++);
                break;
            case 0x63:
                pal_fade_in(*p++);
                break;
            case 0x64:
                pal_save();
                break;
            case 0x65:
                pal_restore();
                break;
            case 0x66:
                for (i = 0; i < 16; i++)
                    g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0xFF;
                pal_apply();
                g_pal_shown = 2;
                break;
            case 0x67:
                pal_white_out(*p++);
                break;
            case 0x68:
                pal_white_in(*p++);
                break;
            case 0x69:
                pal_undim();
                break;
            case 0x6A:
                pal_dim();
                break;
            case 0x6B:
                pal_dim_in(*p++);
                break;
            case 0x6C:
                fade_out(*p++);
                break;
            case 0x80:
                CD(cd_play(*p++));
                break;
            case 0x81:
                CD(cd_pause_mark());
                break;
            case 0x82:
                CD(cd_stop());
                break;
            case 0x83:
                p++;
                break;
            case 0x84:
                p++;
                break;
            case 0x85:
                CD(cd_stop2());
                break;
            case 0x86:
                CD(cd_wait());
                break;
            case 0x87:
                g_state.flags[100] = *p++;
                break;
            case 0xA0:
                SE(se_load(*p++));
                break;
            case 0xA1:
                SE(se_free());
                break;
            case 0xA2: {
                WORD a, b;

                a = *p++;
                b = *p++;
                SE(se_play(a, b * 20));
                break;
            }
            case 0xA3:
                SE(se_stop());
                break;
            case 0xA4:
                SE(se_nop_a(*p++));
                break;
            case 0xA5:
                SE(se_nop_b(*p++));
                break;
            case 0xA6:
                present_all(&g_dirty_rect);
                SE(se_fade());
                break;
            case 0xB0:
                if (!wrapped) {
                    g_state.menu_y += 30;
                    g_state.menu_x = left;
                }
                break;
            case 0xB1:
                g_state.menu_x = 0;
                if (!wrapped)
                    g_state.menu_y += 30;
                break;
            case 0xB2: {
                WORD a;

                if (!g_low) {
                    present_all(&g_dirty_rect);
                    a = wait_icon(g_state.menu_x, g_state.menu_y, 223, g_state.col, g_state.shadow, scenario);
                    if (g_msg_end)
                        return NULL;
                    if (a) {
                        p--;
                        msg_redraw(p);
                    }
                    typing = 1;
                }
                break;
            }
            case 0xB3: {
                WORD a;

                present_all(&g_dirty_rect);
                a = wait_icon(g_state.menu_x, g_state.menu_y, 226, g_state.col, g_state.shadow, scenario);
                if (g_msg_end)
                    return NULL;
                if (a) {
                    p--;
                    msg_redraw(p);
                } else {
                    typing = 1;
                    if (scenario) {
                        g_kept.text_off = g_state.text_off = p - mes;
                        g_kept.menu_x = g_state.menu_x = 16;
                        g_kept.menu_y = g_state.menu_y = 10;
                        g_kept.col = g_state.col;
                        g_kept.shadow = g_state.shadow;
                    }
                }
                break;
            }
            case 0xB4:
                g_state.col = *p;
                p++;
                break;
            case 0xB5:
                g_state.shadow = *p;
                p++;
                break;
            case 0xB6:
                speed = *p++;
                break;
            case 0xB7:
                wait_ticks(*p++);
                break;
            case 0xB8:
                no_skip = 1;
                break;
            case 0xB9:
                left = g_state.menu_x = *p++ << 3;
                break;
            case 0xBA:
                v1 = *p++;
                v1 += *p++ << 8;
                g_state.menu_y = v1;
                break;
            case 0xBB:
                present_all(&g_dirty_rect);
                pal_copy(save, g_pal_target);
                for (i = 0; i < 15; i++) {
                    g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
                    g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
                    g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
                }
                pal_white_out(1);
                wait_ticks(30);
                pal_white_in(1);
                pal_copy(g_pal_target, save);
                g_pal_shown = 3;
                input_clear();
                break;
            case 0xBC:
                quake();
                break;
            case 0xBD:
            case 0xBE:
            case 0xBF:
            case 0xC0:
                v4 = *p++;
                v3 = *p++;
                v1 = *p++;
                if (c == 0xBD && (BYTE)v4 == g_state.a54)
                    break;
                if (c == 0xBF && (BYTE)v4 == g_state.a56)
                    break;
                if (c == 0xC0 && (BYTE)v4 == g_state.cg_no)
                    break;
                trans_cut();
                if (v3 != 0 && v3 != 11)
                    pal_undim();
                if (v3 != 0xFF && v3 != 18)
                    trans_out(v3);
                switch (c) {
                case 0xBD:
                case 0xBE:
                    bg_load((BYTE)v4);
                    break;
                case 0xBF:
                    vis_load((BYTE)v4);
                    break;
                case 0xC0:
                    cg_load((BYTE)v4);
                    break;
                }
                if (g_cd_mode == 2) {
                    CD(cd_stop2());
                    if (g_state.flags[100])
                        CD(cd_play(g_state.flags[100]));
                }
                g_state.flags[100] = 0;
                if (v1 != 0xFF)
                    trans_in(v1);
                if (v4 != 0)
                    wait_ticks(60);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 0xC1:
            case 0xC2:
            case 0xC3:
                v1 = *p++;
                v4 = v1 & 3;
                v1 >>= 2;
                v3 = *p++;
                if (c != 0xC3 && (&g_state.chr_r)[v4] == (BYTE)v3)
                    break;
                trans_cut();
                if (v3 != 0xFF)
                    pal_undim();
                if (c == 0xC3) {
                    v1 = 1;
                    bg_restore(0);
                }
                if (c == 0xC1)
                    bg_restore(v4 + 1);
                chr_show(v4, v3);
                if (!v1)
                    trans_a_half(v4);
                else
                    trans_a();
                wait_ticks(30);
                if (v3 != 0xFF)
                    pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 0xC4:
                v2 = *p++;
                c = *p++;
                v4 = *p++;
                v3 = *p++;
                v1 = *p++;
                trans_cut();
                if (v3 != 0 && v3 != 11)
                    pal_undim();
                if (v3 != 0xFF)
                    trans_out(v3);
                bg_load(v4);
                chr_show(v2, c);
                if (g_cd_mode == 2) {
                    CD(cd_stop2());
                    if (g_state.flags[100])
                        CD(cd_play(g_state.flags[100]));
                }
                g_state.flags[100] = 0;
                if (v1 != 0xFF)
                    trans_in(v1);
                wait_ticks(60);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 0xC5:
            case 0xC6:
                trans_cut();
                pal_undim();
                bg_restore(0);
                if (c == 0xC5) {
                    for (i = 0; i < 3; i++) {
                        v1 = *p++;
                        v4 = v1;
                        v4 &= 3;
                        v1 >>= 2;
                        v3 = *p++;
                        chr_show(v4, v3);
                        if (!v1)
                            trans_a_half(v4);
                        else
                            trans_a();
                    }
                } else {
                    for (i = 0; i < 3; i++) {
                        v4 = *p++ & 3;
                        v3 = *p++;
                        chr_show(v4, v3);
                    }
                    trans_a();
                }
                wait_ticks(30);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 0xC7:
                no_skip = 0;
                break;
            case 0xC8:
                g_state.flags[117] = 1;
                g_state.flags[118] = *p;
                p++;
                g_state.flags[119] = *p;
                p++;
                break;
            case 0xC9:
                msg_redraw(p);
                break;
            case 0xCA:
                claw_1();
                break;
            case 0xCB:
                blood();
                break;
            case 0xCC:
                g_state.flags[120] = 1;
                g_state.flags[121] = *p;
                p++;
                g_state.flags[122] = *p;
                p++;
                break;
            case 0xCD:
                claw_2();
                break;
            }
        } else {
            c <<= 8;
            c += *p++;
            wrapped = 0;
            if (g_state.menu_x >= 592) {
                g_state.menu_y += 30;
                wrapped = 1;
                g_state.menu_x = left;
            }
            if (c) {
                if (c == 0x1FFF)
                    c = 0;
                glyph_draw(g_state.menu_x, g_state.menu_y, c, g_state.col, g_state.shadow);
            }
            g_state.menu_x += 24;
            if (typing && g_skip != 1) {
                if (g_skip_on == 1) {
                    if (!g_can_skip) {
                        if (type)
                            present_all(&g_dirty_rect);
                        wait_ticks(speed);
                    }
                } else {
                    if (type)
                        present_all(&g_dirty_rect);
                    wait_ticks(speed);
                }
            }
        }
        if (g_skip == 1 && (g_input_flags & 0x30)) {
            g_skip = 0;
            input_clear();
        }
        pump_messages();
    }
    if (g_skip)
        present_all(&g_dirty_rect);
    return p;
}
