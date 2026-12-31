#include "match.h"

// FUNCTION 0x406600
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

// FUNCTION 0x406610
void *mem_wire(HGLOBAL h)
{
    return GlobalWire(h);
}

// FUNCTION 0x406620
void mem_unlock(HGLOBAL h)
{
    GlobalUnlock(h);
}

// FUNCTION 0x406630
void mem_unwire(HGLOBAL h)
{
    GlobalUnWire(h);
}
