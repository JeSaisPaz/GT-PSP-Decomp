/* GT PSP EBOOT 0x0042d3b4 - jump thunk to 0x0029df40. */
#include "c2_thunks.h"

void c2_thunk_0042d3b4(void * p0, void * p1)
{
    c2_thunk_target_0029df40(p0, p1);
    return;
}
