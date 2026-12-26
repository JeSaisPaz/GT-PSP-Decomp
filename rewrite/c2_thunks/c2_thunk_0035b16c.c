/* GT PSP EBOOT 0x0035b16c - jump thunk to 0x0035b100. */
#include "c2_thunks.h"

u32 c2_thunk_0035b16c(u32 p0)
{
    return c2_thunk_target_0035b100(p0);
}
