/* GT PSP EBOOT 0x0042d30c - jump thunk to 0x0029d988. */
#include "c2_thunks.h"

void c2_thunk_0042d30c(void * p0, u32 p1)
{
    c2_thunk_target_0029d988(p0, p1);
    return;
}
