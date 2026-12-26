/* GT PSP EBOOT 0x00470884 - jump thunk to 0x00360654. */
#include "c2_thunks.h"

void c2_thunk_00470884(u32 p0)
{
    c2_thunk_target_00360654(p0);
    return;
}
