/* GT PSP EBOOT 0x00343b54 - jump thunk to 0x00343b48. */
#include "c2_thunks.h"

u32 c2_thunk_00343b54(u32 p0, u32 p1)
{
    return c2_thunk_target_00343b48(p0, p1);
}
