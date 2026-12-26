/* GT PSP EBOOT 0x0042d38c - jump thunk to 0x0029dde8. */
#include "c2_thunks.h"

void c2_thunk_0042d38c(void * p0, void * p1)
{
    c2_thunk_target_0029dde8(p0, p1);
    return;
}
