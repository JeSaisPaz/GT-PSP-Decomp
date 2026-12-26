/* GT PSP EBOOT 0x0033ae8c - jump thunk to 0x0033ae18. */
#include "c2_thunks.h"

u32 c2_thunk_0033ae8c(u32 p0, u32 p1)
{
    return c2_thunk_target_0033ae18(p0, p1);
}
