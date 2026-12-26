/* GT PSP EBOOT 0x002bef54 - jump thunk to 0x002beeec. */
#include "c2_thunks.h"

void c2_thunk_002bef54(void * p0)
{
    c2_thunk_target_002beeec(p0);
    return;
}
