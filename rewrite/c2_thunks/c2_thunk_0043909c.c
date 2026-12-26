/* GT PSP EBOOT 0x0043909c - jump thunk to 0x00439074. */
#include "c2_thunks.h"

void c2_thunk_0043909c(void * p0, u32 p1, void * p2)
{
    c2_thunk_target_00439074(p0, p1, p2);
    return;
}
