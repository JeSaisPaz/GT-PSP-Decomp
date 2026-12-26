/* GT PSP EBOOT 0x0029dea4 - jump thunk to 0x0029dd7c. */
#include "c2_thunks.h"

u32 c2_thunk_0029dea4(void * p0, u32 p1, u32 p2, u32 p3)
{
    return c2_thunk_target_0029dd7c(p0, p1, p2, p3);
}
