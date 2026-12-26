/* GT PSP EBOOT 0x0037a89c - jump thunk to 0x003738b0. */
#include "c2_thunks.h"

u32 c2_thunk_0037a89c(u32 p0, u32 p1, u32 p2)
{
    return c2_thunk_target_003738b0(p0, p1, p2);
}
