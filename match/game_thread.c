/* The game runs in this thread, the window in the first one */
#include "match.h"

void game_main(void);

// FUNCTION 0x40E880
DWORD game_thread(void)
{
    game_main();
    return 0;
}
