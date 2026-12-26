/* GT PSP EBOOT 0x0042d2ec - jump thunk to 0x0029dee4. */
#include "c2_thunks.h"

void c2_thunk_0042d2ec(void * p0, void * p1)
{
    c2_thunk_target_0029dee4(p0, p1);
    return;
}
