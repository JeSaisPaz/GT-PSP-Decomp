/* GT PSP EBOOT 0x00438048 - jump thunk to 0x0031bd24. */
#include "c2_thunks.h"

void c2_thunk_00438048(void * p0, u32 p1)
{
    c2_thunk_target_0031bd24(p0, p1);
    return;
}
