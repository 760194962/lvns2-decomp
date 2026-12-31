/* Width of a Shift-JIS string. Shared with To Heart (LVNS3) */
#include "match.h"

// FUNCTION 0x40DCA0
short sjis_strlen(BYTE *s)
{
    short n;
    BYTE  c;

    n = 0;
    while ((c = *s++) != 0) {
        if (c < 0x80) {
            n++;
        } else {
            n += 2;
            s++;
        }
    }
    return n;
}
