/* GT PSP EBOOT 0x0032b948 - jump thunk to 0x0032b854. */
#include "c2_thunks.h"

u32 c2_thunk_0032b948(u32 p0, u32 p1)
{
    return c2_thunk_target_0032b854(p0, p1);
}
