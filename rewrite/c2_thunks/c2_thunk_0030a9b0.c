/* GT PSP EBOOT 0x0030a9b0 - jump thunk to 0x0030d080. */
#include "c2_thunks.h"

s64 c2_thunk_0030a9b0(u32 p0)
{
    return c2_thunk_target_0030d080(p0);
}
