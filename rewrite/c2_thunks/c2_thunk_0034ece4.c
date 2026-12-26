/* GT PSP EBOOT 0x0034ece4 - jump thunk to 0x0034e93c. */
#include "c2_thunks.h"

void c2_thunk_0034ece4(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4)
{
    c2_thunk_target_0034e93c(p0, p1, p2, p3, p4);
    return;
}
