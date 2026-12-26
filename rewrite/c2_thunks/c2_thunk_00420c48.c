/* GT PSP EBOOT 0x00420c48 - jump thunk to 0x0029d9c8. */
#include "c2_thunks.h"

void c2_thunk_00420c48(void * p0, u32 p1)
{
    c2_thunk_target_0029d9c8(p0, p1);
    return;
}
