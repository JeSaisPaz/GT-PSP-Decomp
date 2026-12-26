/* GT PSP EBOOT 0x0042d39c - jump thunk to 0x0029de74. */
#include "c2_thunks.h"

void c2_thunk_0042d39c(u32 p0, void * p1)
{
    c2_thunk_target_0029de74(p0, p1);
    return;
}
