/* GT PSP EBOOT 0x00267a34 - jump thunk to 0x0027d0f4. */
#include "c2_thunks.h"

void c2_thunk_00267a34(u32 p0, u32 p1)
{
    c2_thunk_target_0027d0f4(p0, p1);
    return;
}
