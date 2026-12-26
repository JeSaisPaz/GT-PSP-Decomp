/* GT PSP EBOOT 0x0042d2fc - jump thunk to 0x0029d91c. */
#include "c2_thunks.h"

void c2_thunk_0042d2fc(void * p0, u32 p1)
{
    c2_thunk_target_0029d91c(p0, p1);
    return;
}
