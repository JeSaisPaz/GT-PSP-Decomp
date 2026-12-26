/* GT PSP EBOOT 0x002881bc - jump thunk to 0x00288174. */
#include "c2_thunks.h"

void c2_thunk_002881bc(u32 p0)
{
    c2_thunk_target_00288174(p0);
    return;
}
