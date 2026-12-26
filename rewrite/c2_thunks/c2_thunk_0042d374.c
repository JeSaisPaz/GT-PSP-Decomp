/* GT PSP EBOOT 0x0042d374 - jump thunk to 0x0029dc8c. */
#include "c2_thunks.h"

void *c2_thunk_0042d374(void * p0, u32 p1, u32 p2, u32 p3)
{
    return c2_thunk_target_0029dc8c(p0, p1, p2, p3);
}
