/* GT PSP EBOOT 0x0034f7ac - jump thunk to 0x0034f258. */
#include "c2_thunks.h"

void c2_thunk_0034f7ac(void * p0, void * p1, u32 p2, u32 p3, u32 p4, u32 p5)
{
    c2_thunk_target_0034f258(p0, p1, p2, p3, p4, p5);
    return;
}
