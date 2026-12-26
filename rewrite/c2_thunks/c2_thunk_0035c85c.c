/* GT PSP EBOOT 0x0035c85c - jump thunk to 0x0035c804. */
#include "c2_thunks.h"

u32 c2_thunk_0035c85c(void * p0, u32 p1)
{
    return c2_thunk_target_0035c804(p0, p1);
}
