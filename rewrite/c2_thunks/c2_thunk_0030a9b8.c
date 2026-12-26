/* GT PSP EBOOT 0x0030a9b8 - jump thunk to 0x0030d148. */
#include "c2_thunks.h"

s64 c2_thunk_0030a9b8(u32 p0)
{
    return c2_thunk_target_0030d148(p0);
}
