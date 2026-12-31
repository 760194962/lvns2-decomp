/* Types a message, obeying the commands inside it */
#include "match.h"
#include "state.h"

// SYMBOL 0x41A580 g_state
// SYMBOL 0x41C670 g_kept
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41A560 g_knj
// SYMBOL 0x41D752 g_msg_end
// SYMBOL 0x41D830 g_pal_target
// SYMBOL 0x41D7F0 g_low
// SYMBOL 0x41D8CE g_skip_on
// SYMBOL 0x41DA28 g_can_skip
// ?SYMBOL 0x41BDAE g_41BDAE
// ?SYMBOL 0x41332C g_text_ask
// ?SYMBOL 0x404B00 nop_404b00
// ?SYMBOL 0x404B10 nop_404b10
// ?SYMBOL 0x401980 nop_401980
// ?SYMBOL 0x405F30 msg_redraw
// SYMBOL 0x402700 wait_icon

typedef struct { BYTE r, g, b, f; } Pal;

extern State   g_kept;
extern HGLOBAL g_scn_event, g_scn_text, g_knj;
extern WORD    g_msg_end, g_input_flags, g_low, g_skip_on, g_can_skip;
extern BYTE    g_pal_shown, g_save_valid, g_slot, g_41BDAE, g_text_ask[];
extern int     g_cd_mode;
extern Pal     g_pal_target[16];

void *mem_wire(HGLOBAL h), *mem_lock_once(HGLOBAL h);
void  mem_unwire(HGLOBAL h);
BYTE *msg_command(BYTE *p), *choice(BYTE *p);
void  wait_ticks(short n), wait_confirm(void), input_clear(void);
void  scn_load(BYTE no, BYTE start);
void  present_all(RECT *r);
void  state_keep_a(void), state_keep_b(void), state_return(short fade);
void  bg_load(BYTE no), bg_restore(BYTE n), bg_free(void), bg_fill(WORD col);
void  buffer_copy(HGLOBAL dst, HGLOBAL src);
void  trans_out(short n), trans_in(short n), trans_cut(void);
void  trans_half(short n), trans_lines(void), trans_lines_half(short n);
void  trans_a(void), trans_a_half(short n), trans_b(void), trans_b_half(short n);
void  cg_load(short no), vis_load(short no);
void  chr_load(BYTE no), chr_free(BYTE no);
short chr_draw(BYTE pos, BYTE no);
char  ask_yesno(BYTE *text);
void  log_add(BYTE msg);
void  pal_apply(void), pal_black(void), pal_save(void), pal_restore(void), pal_undim(void), pal_dim(void), pal_dim_in(void), fade_out(void);
void  pal_fade_out(short n), pal_fade_in(short n), pal_white_out(short n), pal_white_in(short n);
void  pal_copy(Pal *dst, Pal *src);
void  cd_play(BYTE n), cd_pause_mark(void), cd_stop(void), cd_stop2(void);
void  nop_401980(void), quake(void), nop_404b00(BYTE n), nop_404b10(short n);
WORD  random_byte(int n);
void  save_write(WORD n), credits(WORD n);
void  se_load(BYTE no), se_free(void), se_play(WORD loops, WORD param), se_stop(void), se_wait(void);
BYTE *parse_2hex(BYTE *p, WORD *n), *parse_2digits(BYTE *p, WORD *n);
void  glyph_draw(short x, short y, short no, WORD col, WORD shadow);
void  msg_redraw(BYTE *end);
short wait_icon(short x, short y, short glyph, WORD col, WORD shadow, int allow);

#define LOW(w) (*(BYTE *)&(w))

extern int ctx_script_run_0,ctx_script_run_1,ctx_script_run_2,ctx_script_run_3,ctx_script_run_4,ctx_script_run_5;
// FUNCTION 0x401000
BYTE *script_run(short x, short y, BYTE *p, WORD col, WORD shadow, int type, int scenario)
{
    Pal   save[16];
    BYTE *mes;
    WORD  c, a, b, no, v, wrapped;
    BYTE  speed, typing, no_skip, d;
    short i, r;

    input_clear();
    if (scenario) {
        mes = mem_lock_once(g_scn_text);
        g_kept.text_off = g_state.text_off = p - mes;
        g_kept.menu_x = x;
        g_kept.menu_y = y;
        g_kept.col = col;
        g_kept.shadow = shadow;
        state_keep_b();
    }
    speed = g_41BDAE;
    no_skip = 0;
    typing = 1;
    g_state.menu_x = x;
    g_state.menu_y = y;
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
        if (c == '$')
            break;
        if (c < 0x80) {
            switch (LOW(c)) {
            case '<':
                pal_fade_in(2);
                break;
            case '>':
                pal_fade_out(2);
                break;
            case 'A':
            case 'a':
                trans_cut();
                pal_undim();
                bg_restore(0);
                if (c == 'A') {
                    for (i = 0; i < 3; i++) {
                        c = *p++;
                        switch (c) {
                        case 'C':
                            c = 2;
                            b = 1;
                            break;
                        case 'L':
                            c = 0;
                            b = 1;
                            break;
                        case 'R':
                            c = 1;
                            b = 1;
                            break;
                        case 'c':
                            c = 2;
                            b = 0;
                            break;
                        case 'l':
                            c = 0;
                            b = 0;
                            break;
                        case 'r':
                            c = 1;
                            b = 0;
                            break;
                        }
                        p = parse_2hex(p, &a);
                        while (chr_draw(c, a) != 1)
                            chr_load(a);
                        if (b == 0)
                            trans_a_half(c);
                        else
                            trans_a();
                    }
                } else {
                    for (i = 0; i < 3; i++) {
                        c = *p++;
                        switch (c) {
                        case 'C':
                            c = 2;
                            b = 1;
                            break;
                        case 'L':
                            c = 0;
                            b = 1;
                            break;
                        case 'R':
                            c = 1;
                            b = 1;
                            break;
                        case 'c':
                            c = 2;
                            b = 0;
                            break;
                        case 'l':
                            c = 0;
                            b = 0;
                            break;
                        case 'r':
                            c = 1;
                            b = 0;
                            break;
                        }
                        p = parse_2hex(p, &a);
                        while (chr_draw(c, a) != 1)
                            chr_load(a);
                    }
                    trans_a();
                }
                wait_ticks(30);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 'B':
            case 'E':
            case 'H':
            case 'V':
                p = parse_2digits(p, &no);
                p = parse_2digits(p, &a);
                p = parse_2digits(p, &b);
                if (c == 'B' && g_state.a54 == LOW(no))
                    break;
                if (c == 'V' && g_state.a56 == LOW(no))
                    break;
                if (c == 'H' && g_state.cg_no == LOW(no))
                    break;
                trans_cut();
                if (a != 0 && a != 11)
                    pal_undim();
                if (a != 99)
                    trans_out(a);
                switch (c) {
                case 'B':
                case 'E':
                    bg_load(no);
                    break;
                case 'H':
                    cg_load(LOW(no));
                    break;
                case 'V':
                    vis_load(LOW(no));
                    break;
                }
                if (g_cd_mode == 2) {
                    cd_stop2();
                    if (g_state.flags[84])
                        cd_play(g_state.flags[84]);
                }
                g_state.flags[84] = 0;
                if (b != 99)
                    trans_in(b);
                if (no != 0)
                    wait_ticks(60);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 'C':
            case 'D':
            case 'c':
                v = c;
                c = *p++;
                switch (c) {
                case 'C':
                    c = 2;
                    b = 1;
                    break;
                case 'L':
                    c = 0;
                    b = 1;
                    break;
                case 'R':
                    c = 1;
                    b = 1;
                    break;
                case 'c':
                    c = 2;
                    b = 0;
                    break;
                case 'l':
                    c = 0;
                    b = 0;
                    break;
                case 'r':
                    c = 1;
                    b = 0;
                    break;
                }
                p = parse_2hex(p, &a);
                if ((v == 'C' || v == 'c') && (&g_state.chr_r)[c] == LOW(a))
                    break;
                trans_cut();
                if (a != 0x99)
                    pal_undim();
                if (v == 'D') {
                    bg_restore(0);
                    b = 1;
                }
                if (v == 'C')
                    bg_restore(c + 1);
                while (chr_draw(c, a) != 1)
                    chr_load(a);
                if (b == 0)
                    trans_a_half(c);
                else
                    trans_a();
                wait_ticks(30);
                if (a != 0x99)
                    pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 'F':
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
            case 'K':
            case 'k':
                if (g_low)
                    break;
                present_all(&g_dirty_rect);
                r = wait_icon(g_state.menu_x, g_state.menu_y, 0x66, g_state.col, g_state.shadow, scenario);
                if (g_msg_end)
                    return 0;
                if (r) {
                    p--;
                    msg_redraw(p);
                }
                typing = 1;
                break;
            case 'M':
                c = *p;
                if (c == 'f') {
                    p++;
                    cd_pause_mark();
                } else if (c == 'w') {
                    p++;
                    cd_stop2();
                } else if (c == 's') {
                    p++;
                    cd_stop();
                } else if (c == 'n') {
                    p++;
                    p = parse_2digits(p, &c);
                    g_state.flags[84] = c;
                } else {
                    p = parse_2digits(p, &c);
                    cd_play(c);
                }
                break;
            case 'P':
                c = *p++;
                switch (c) {
                default:
                    p--;
                    p = parse_2digits(p, &c);
                    p = parse_2digits(p, &a);
                    se_play(LOW(c), (BYTE)(LOW(a) * 20));
                    break;
                case 'c':
                    p = parse_2digits(p, &c);
                    nop_404b00(c);
                    break;
                case 'd':
                    p = parse_2digits(p, &c);
                    nop_404b10(LOW(c));
                    break;
                case 'f':
                    se_free();
                    break;
                case 'l':
                    p = parse_2digits(p, &c);
                    se_load(c);
                    break;
                case 's':
                    se_stop();
                    break;
                case 'w':
                    present_all(&g_dirty_rect);
                    se_wait();
                    break;
                }
                break;
            case 'Q':
                quake();
                break;
            case 'S':
                c = *p++;
                switch (c) {
                case 'C':
                case 'c':
                    c = 2;
                    break;
                case 'L':
                case 'l':
                    c = 0;
                    break;
                case 'R':
                case 'r':
                    c = 1;
                    break;
                }
                p = parse_2hex(p, &v);
                p = parse_2digits(p, &no);
                p = parse_2digits(p, &a);
                p = parse_2digits(p, &b);
                trans_cut();
                if (a != 0 && a != 11)
                    pal_undim();
                if (a != 99)
                    trans_out(a);
                bg_load(no);
                while (chr_draw(c, v) != 1)
                    chr_load(v);
                if (g_cd_mode == 2) {
                    cd_stop2();
                    if (g_state.flags[84])
                        cd_play(g_state.flags[84]);
                }
                g_state.flags[84] = 0;
                if (b != 99)
                    trans_in(b);
                wait_ticks(60);
                pal_dim();
                msg_redraw(p);
                input_clear();
                break;
            case 'X':
            case 'Y':
                a = *p++ - '0';
                while (*p >= '0' && *p <= '9')
                    a = a * 10 + *p++ - '0';
                if (c == 'X')
                    x = g_state.menu_x = a * 8;
                else
                    g_state.menu_y = a;
                break;
            case 'b':
                d = *p++ - '0';
                if (d > 9)
                    d -= 0x27;
                g_state.shadow = d;
                break;
            case 'd':
                c = *p++ - '0';
                if (c > 9)
                    c += 0xD9;
                wait_ticks(c << 4);
                break;
            case 'f':
                d = *p++ - '0';
                if (d > 9)
                    d -= 0x27;
                g_state.col = d;
                break;
            case 'm':
                g_state.menu_x = 0;
                if (!wrapped)
                    g_state.menu_y += 30;
                break;
            case 'p':
                present_all(&g_dirty_rect);
                r = wait_icon(g_state.menu_x, g_state.menu_y, 0x67, g_state.col, g_state.shadow, scenario);
                if (g_msg_end)
                    return 0;
                if (r) {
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
            case 'r':
                if (!wrapped) {
                    g_state.menu_x = x;
                    g_state.menu_y += 30;
                }
                break;
            case 's':
                speed = *p++ - '0';
                if (speed > 9)
                    speed -= 0x27;
                break;
            case 'x':
                no_skip = 1;
                break;
            case '{':
                pal_dim();
                break;
            case '}':
                pal_undim();
                break;
            }
        } else {
            c = ((c - 0x80) << 8) + *p++;
            wrapped = 0;
            if (c == 0x57 || c == 0x58) {
                if (g_state.menu_x >= 616) {
                    g_state.menu_y += 30;
                    wrapped = 1;
                    g_state.menu_x = x;
                }
            } else if (g_state.menu_x >= 592) {
                g_state.menu_y += 30;
                wrapped = 1;
                g_state.menu_x = x;
            }
            if (c) {
                if (c == 0x7FFF)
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
