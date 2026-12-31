/* Everything that goes into a save file: 4206 bytes at 0x41A580.
   The same members as in SIZUKU.EXE, in another order, with 128 flags instead of 90. */
typedef struct { BYTE scn, msg; } LogEntry;

typedef struct {
    BYTE     a0[37];            /* the first 32 bytes are random in a save file */
    BYTE     old_r, old_c, old_l;   /* 0x41A5A5: not in SIZUKU; set and read next to chr_r/c/l */
    WORD     a44;               /* 0x41A5A8 */
    BYTE     scn_no;            /* 0x41A5AA */
    BYTE     cd_no;             /* 0x41A5AB */
    BYTE     se_no;
    BYTE     se_playing;
    WORD     se_loops;          /* 0x41A5AE */
    WORD     se_param;
    BYTE     a54;               /* 0x41A5B2 */
    BYTE     bg_no;             /* 0x41A5B3 */
    BYTE     a56;
    BYTE     cg_no;             /* 0x41A5B5 */
    BYTE     chr_r, chr_c, chr_l;   /* 0x41A5B6 */
    BYTE     a57;               /* 0x41A5B9 */
    WORD     sum;               /* 0x41A5BA */
    BYTE     flags[128];        /* 0x41A5BC */
    WORD     text_off;          /* 0x41A63C */
    WORD     menu_x, menu_y;    /* 0x41A63E */
    WORD     col, shadow;       /* 0x41A642 */
    BYTE     a198[2];
    WORD     log_count;         /* 0x41A648 */
    WORD     a176;              /* 0x41A64A */
    LogEntry log[2000];         /* 0x41A64C */
    BYTE     a4178;             /* 0x41B5EC */
    BYTE     key;
} State;

extern State g_state;           /* 0x41A580 */
