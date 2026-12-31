/* Runs the event half of a scenario: pictures, music, jumps, flags */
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
short wait_icon(short x, int y, short glyph, WORD col, WORD shadow, int allow);
BYTE *script_run(short x, short y, BYTE *p, WORD col, WORD shadow, int type, int scenario);

// FUNCTION 0x40C010
void scn_vars_init(void)
{
    BYTE *p, *base, *text;
    BYTE  op, no, v;
    short run;

    base = mem_wire(g_scn_event);
    run = 1;
    p = base + g_state.a44;
    do {
        g_state.a44 = p - base;
        op = *p++;
        switch (op) {
        case 0:
            run = 0;
            g_msg_end = 1;
            break;
        case 1:
            p = msg_command(p);
            if (g_msg_end)
                run = 0;
            break;
        case 2: {
            WORD ret;

            g_state.a44 = ((WORD *)base)[*p + 1];
            ret = p - base + 1;

            scn_vars_init();
            p = base + ret;
            break;
        }
        case 3:
            wait_ticks(*p++);
            break;
        case 4:
            no = p[0];
            v = p[1];
            mem_unwire(g_scn_event);
            scn_load(no, 1);
            base = mem_wire(g_scn_event);
            g_state.a44 = ((WORD *)base)[v + 1];
            p = base + g_state.a44;
            break;
        case 5:
            present_all(&g_dirty_rect);
            p = choice(p);
            if (g_msg_end)
                run = 0;
            break;
        case 0x6:
            wait_confirm();
            break;
        case 0x7:
            g_state.a44 = p - base;
            state_keep_a();
            break;
        case 0x8:
            state_return(1);
            break;
        case 0xA:
            bg_load(*p++);
            break;
        case 0xB:
        case 0xF:
            bg_restore(0);
            break;
        case 0xC:
        case 0x10:
            bg_restore(1);
            break;
        case 0xD:
        case 0x11:
            bg_restore(2);
            break;
        case 0xE:
        case 0x12:
            bg_restore(3);
            break;
        case 0x13:
            bg_free();
            break;
        case 0x14:
            bg_fill(*p++);
            buffer_copy(g_front_buffer, g_back_buffer);
            present_all(0);
            break;
        case 0x15:
            trans_out(*p++);
            break;
        case 0x16:
            cg_load(*p++);
            break;
        case 0x17:
            vis_load(*p++);
            break;
        case 0x1E:
            chr_load(*p++);
            break;
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            if (op == 0x1F)
                v = 0;
            else if (op == 0x22)
                v = 0;
            else if (op == 0x20)
                v = 1;
            else
                v = op == 0x23 ? 1 : 2;
            no = *p++;
            while (chr_draw(v, no) != 1)
                chr_load(no);
            break;
        case 0x25:
            chr_free(*p++);
            break;
        case 0x28:
            trans_cut();
            break;
        case 0x29:
            trans_half(0);
            break;
        case 0x2A:
            trans_half(1);
            break;
        case 0x2B:
            trans_half(2);
            break;
        case 0x2C:
            trans_lines();
            break;
        case 0x2D:
            trans_lines_half(0);
            break;
        case 0x2E:
            trans_lines_half(1);
            break;
        case 0x2F:
            trans_lines_half(2);
            break;
        case 0x30:
            trans_a();
            break;
        case 0x31:
            trans_a_half(0);
            break;
        case 0x32:
            trans_a_half(1);
            break;
        case 0x33:
            trans_a_half(2);
            break;
        case 0x34:
            trans_b();
            break;
        case 0x35:
            trans_b_half(0);
            break;
        case 0x36:
            trans_b_half(1);
            break;
        case 0x37:
            trans_b_half(2);
            break;
        case 0x38:
            trans_in(*p++);
            break;
        case 0x3C:
            p += (char)*p + 1;
            break;
        case 0x3D:
            if (g_state.flags[p[0]] == p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x3E:
            if (g_state.flags[p[0]] != p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x3F:
            if (g_state.flags[p[0]] > p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x40:
            if (g_state.flags[p[0]] < p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x41:
            if (g_state.flags[p[0]] >= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x42:
            if (g_state.flags[p[0]] <= p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x43:
            if (ask_yesno(g_text_ask))
                p += (char)*p;
            p++;
            break;
        case 0x44:
            if (!ask_yesno(g_text_ask))
                p += (char)*p;
            p++;
            break;
        case 0x45:
            if (g_state.flags[p[0]] & 1 << p[1])
                p += (char)p[2];
            p += 3;
            break;
        case 0x46:
            if (g_input_flags & 0x20)
                p += (char)*p;
            p++;
            break;
        case 0x47:
            g_state.flags[p[0]] = p[1];
            p += 2;
            break;
        case 0x48:
            g_state.flags[p[0]] += p[1];
            p += 2;
            break;
        case 0x51:
        case 0x54: {
            DWORD off;

            v = *p++;
            log_add(v);
            text = mem_wire(g_scn_text);
            off = ((WORD *)text)[v + 1];
            mem_wire(g_front_buffer);
            mem_wire(g_knj);
            script_run(16, 10, text + off, 15, 0, 1, 1);
            mem_unwire(g_knj);
            mem_unwire(g_front_buffer);
            mem_unwire(g_scn_text);
            if (g_msg_end)
                run = 0;
            else if (op == 0x54)
                trans_cut();
            break;
        }
        case 0x52:
            switch (*p++) {
            case 0:
                trans_cut();
                break;
            case 1:
                trans_lines();
                break;
            }
            break;
        case 0x5A:
            pal_apply();
            break;
        case 0x5B:
            pal_black();
            break;
        case 0x5C:
            pal_fade_out(*p++);
            break;
        case 0x5D:
            pal_fade_in(*p++);
            break;
        case 0x5E:
            pal_save();
            break;
        case 0x5F:
            pal_restore();
            break;
        case 0x60: {
            short i;

            for (i = 0; i < 16; i++)
                g_pal_target[i].r = g_pal_target[i].g = g_pal_target[i].b = 0xFF;
            pal_apply();
            g_pal_shown = 2;
            break;
        }
        case 0x61:
            pal_white_out(*p++);
            break;
        case 0x62:
            pal_white_in(*p++);
            break;
        case 0x63:
            pal_undim();
            break;
        case 0x64:
            pal_dim();
            break;
        case 0x65:
            pal_dim_in();
            break;
        case 0x66:
            fade_out();
            break;
        case 0x68: {            /* unused command */
            BYTE t;

            t = 0;
            break;
        }
        case 0x6E:
            cd_play(*p++);
            break;
        case 0x6F:
            cd_pause_mark();
            break;
        case 0x70:
            cd_stop();
            break;
        case 0x71:
            p++;
            break;
        case 0x72:
            p++;
            break;
        case 0x73:
            cd_stop2();
            break;
        case 0x78: {
            short n;

            n = *p++;
            if (n < 240)
                g_state.flags[11 + (short)(n / 8)] |= 1 << n % 8;
            break;
        }
        case 0x79:
            nop_401980();
            break;
        case 0x7A:
            quake();
            break;
        case 0x7B:
            g_state.flags[p[0]] = random_byte(2) * p[1] / 256;
            p += 2;
            break;
        case 0x7C:
            g_state.flags[11 + (g_state.scn_no >> 3)] |= 1 << (g_state.scn_no & 7);
            g_state.flags[10] = 1;
            state_keep_b();
            save_write(g_slot);
            break;
        case 0x7D:
            g_save_valid = 0;
            credits(*p++);
            break;
        case 0x7E: {
            BYTE n; WORD bits; short i; WORD bit;

            bits = g_state.flags[86];
            bits = (bits << 8) + g_state.flags[85];
            bits |= 1 << *p++;
            g_state.flags[85] = bits;
            g_state.flags[86] = bits >> 8;
            for (i = 0, n = 0; i < 16; i++) {
                bit = 1 << i;
                if (bit & bits)
                    n++;
            }
            if (n == 1)
                g_state.flags[0] = 2;
            else if (n == 3)
                g_state.flags[0] = 1;
            else if (g_state.flags[70] == 1)
                g_state.flags[0] = 3;
            break;
        }
        case 0x82:
            se_load(*p++);
            break;
        case 0x83:
            se_free();
            break;
        case 0x84:
            se_play(p[0], p[1]);
            p += 2;
            break;
        case 0x85:
            se_stop();
            break;
        case 0x86:
            nop_404b00(*p++);
            break;
        case 0x87:
            nop_404b10(*p++);
            break;
        case 0x88:
            se_wait();
            break;
        }
    next:
        random_byte(1);
        pump_messages();
    } while (run);
    mem_unwire(g_scn_event);
}
