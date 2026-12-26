/* GT PSP EBOOT 0x0042d34c - jump thunk to 0x0029dc2c. */
#include "c2_thunks.h"

void c2_thunk_0042d34c(void * p0, void * p1)
{
    c2_thunk_target_0029dc2c(p0, p1);
    return;
}
