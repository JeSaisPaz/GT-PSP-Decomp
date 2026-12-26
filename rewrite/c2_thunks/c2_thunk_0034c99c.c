/* GT PSP EBOOT 0x0034c99c - jump thunk to 0x0044e670. */
#include "c2_thunks.h"

void c2_thunk_0034c99c(void * p0, void * p1, void * p2, void * p3)
{
    c2_thunk_target_0044e670(p0, p1, p2, p3);
    return;
}
