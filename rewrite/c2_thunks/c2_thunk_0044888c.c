/* GT PSP EBOOT 0x0044888c - jump thunk to 0x0031bd24. */
#include "c2_thunks.h"

void c2_thunk_0044888c(void * p0, u32 p1)
{
    c2_thunk_target_0031bd24(p0, p1);
    return;
}
