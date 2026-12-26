/* GT PSP EBOOT 0x0042d334 - jump thunk to 0x0029dad8. */
#include "c2_thunks.h"

void c2_thunk_0042d334(void * p0, void * p1)
{
    c2_thunk_target_0029dad8(p0, p1);
    return;
}
