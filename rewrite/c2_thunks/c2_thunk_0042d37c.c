/* GT PSP EBOOT 0x0042d37c - jump thunk to 0x0029dcf8. */
#include "c2_thunks.h"

void c2_thunk_0042d37c(void * p0, void * p1)
{
    c2_thunk_target_0029dcf8(p0, p1);
    return;
}
