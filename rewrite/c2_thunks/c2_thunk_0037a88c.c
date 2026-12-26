/* GT PSP EBOOT 0x0037a88c - jump thunk to 0x00373524. */
#include "c2_thunks.h"

u32 c2_thunk_0037a88c(u32 p0, u32 p1, u32 p2)
{
    return c2_thunk_target_00373524(p0, p1, p2);
}
