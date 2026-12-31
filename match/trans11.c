/* Transition 11. Shared with To Heart (LVNS3) */
#include "match.h"

// SYMBOL 0x40DB70 present_all
// SYMBOL 0x40D670 buffer_copy
// SYMBOL 0x4132D0 pal_apply

void  buffer_copy(HGLOBAL dst, HGLOBAL src);
void  present_all(RECT *dirty);
void  pal_apply(void);

// FUNCTION 0x403CF0
void trans_in_11(void)
{
    pal_apply();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(NULL);
}
