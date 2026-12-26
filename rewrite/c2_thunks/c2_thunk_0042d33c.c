/* GT PSP EBOOT 0x0042d33c - jump thunk to 0x0029db3c. */
#include "c2_thunks.h"

void *c2_thunk_0042d33c(void * p0, u32 p1)
{
    return c2_thunk_target_0029db3c(p0, p1);
}
