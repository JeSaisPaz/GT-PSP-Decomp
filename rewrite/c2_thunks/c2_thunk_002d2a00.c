/* GT PSP EBOOT 0x002d2a00 - jump thunk to 0x0043a4e8. */
#include "c2_thunks.h"

void c2_thunk_002d2a00(void * p0, void * p1, void * p2)
{
    c2_thunk_target_0043a4e8(p0, p1, p2);
    return;
}
