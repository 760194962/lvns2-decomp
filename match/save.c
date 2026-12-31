#include "match.h"

// SYMBOL 0x40D2C0 random_byte
// SYMBOL 0x41A648 g_log_count
// SYMBOL 0x41A64C g_log
// SYMBOL 0x41A5AA g_scn_no

typedef struct { BYTE scn, msg; } LogEntry;

extern WORD     g_log_count;
extern LogEntry g_log[2000];
extern BYTE     g_scn_no;

WORD random_byte(int lo);

#define SAVE_SIZE 4206u

typedef struct {
    BYTE a[58];
    WORD sum;
    BYTE b[4145];
    BYTE key;
} Save;

// FUNCTION 0x40DF80
void save_encode(Save *s)
{
    BYTE *p; WORD sum; BYTE k; short i; WORD w;

    random_byte(1);
    for (i = 0; i < 16; i++) {
        w = random_byte(2);
        w <<= 8;
        w += random_byte(2);
        ((WORD *)s)[i] = w;
    }
    memset(s->a + 32, 0, 5);
    s->sum = 0;
    s->key = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    s->sum = sum;
    p = (BYTE *)s;
    k = random_byte(1);
    for (i = 0; i < SAVE_SIZE; i++) {
        *p++ += k;
        k -= 0x57;
    }
}

// FUNCTION 0x40E020
int save_decode(Save *s)
{
    BYTE *p; BYTE k; WORD want, sum; short i;

    k = s->key;
    p = (BYTE *)s + SAVE_SIZE;
    for (i = 0; i < SAVE_SIZE; i++) {
        p--; *p -= k;
        k += 0x57;
    }
    want = s->sum;
    s->key = 0;
    s->sum = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    sum -= want;
    return sum == 0;
}

// ?FUNCTION 0x405ED0
BYTE *parse_2digits(BYTE *s, WORD *out)
{
    WORD c, d;

    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else
        c = 0;
    *out = c * 10;
    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else
        c = 0;
    *out += c;
    return s;
}
