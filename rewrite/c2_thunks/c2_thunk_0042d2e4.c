/* GT PSP EBOOT 0x0042d2e4 - jump thunk to 0x0029dbe4. */
#include "c2_thunks.h"

void *c2_thunk_0042d2e4(void * p0, u32 p1)
{
    return c2_thunk_target_0029dbe4(p0, p1);
}
