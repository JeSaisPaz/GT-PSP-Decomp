/* GT PSP EBOOT 0x0043a1cc - jump thunk to 0x0043a19c. */
#include "c2_thunks.h"

void c2_thunk_0043a1cc(void * p0, u32 p1, void * p2)
{
    c2_thunk_target_0043a19c(p0, p1, p2);
    return;
}
