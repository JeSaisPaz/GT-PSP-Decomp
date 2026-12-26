/* GT PSP EBOOT 0x0042d324 - jump thunk to 0x0029da28. */
#include "c2_thunks.h"

void c2_thunk_0042d324(void * p0, void * p1)
{
    c2_thunk_target_0029da28(p0, p1);
    return;
}
