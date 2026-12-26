/* GT PSP EBOOT 0x00438f94 - jump thunk to 0x00438f6c. */
#include "c2_thunks.h"

void c2_thunk_00438f94(void * p0, u32 p1, void * p2)
{
    c2_thunk_target_00438f6c(p0, p1, p2);
    return;
}
