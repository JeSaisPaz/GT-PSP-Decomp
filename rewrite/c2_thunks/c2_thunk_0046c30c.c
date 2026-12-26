/* GT PSP EBOOT 0x0046c30c - jump thunk to 0x0046c238. */
#include "c2_thunks.h"

u32 c2_thunk_0046c30c(void * p0)
{
    return c2_thunk_target_0046c238(p0);
}
