/* GT PSP EBOOT 0x00305394 - jump thunk to 0x00305360. */
#include "c2_thunks.h"

void c2_thunk_00305394(u32 p0)
{
    c2_thunk_target_00305360(p0);
    return;
}
