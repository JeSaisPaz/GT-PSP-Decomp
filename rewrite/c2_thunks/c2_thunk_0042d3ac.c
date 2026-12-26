/* GT PSP EBOOT 0x0042d3ac - jump thunk to 0x0029deac. */
#include "c2_thunks.h"

void c2_thunk_0042d3ac(u32 p0, void * p1)
{
    c2_thunk_target_0029deac(p0, p1);
    return;
}
