/* GT PSP EBOOT 0x0044c3d4 - jump thunk to 0x0044c3ac. */
#include "c2_thunks.h"

void c2_thunk_0044c3d4(void * p0, u32 p1, void * p2)
{
    c2_thunk_target_0044c3ac(p0, p1, p2);
    return;
}
