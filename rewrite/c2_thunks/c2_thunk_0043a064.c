/* GT PSP EBOOT 0x0043a064 - jump thunk to 0x0031bd24. */
#include "c2_thunks.h"

void c2_thunk_0043a064(void * p0, u32 p1)
{
    c2_thunk_target_0031bd24(p0, p1);
    return;
}
