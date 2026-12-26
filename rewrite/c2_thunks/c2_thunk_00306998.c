/* GT PSP EBOOT 0x00306998 - jump thunk to 0x00306988. */
#include "c2_thunks.h"

u32 c2_thunk_00306998(u32 p0)
{
    return c2_thunk_target_00306988(p0);
}
