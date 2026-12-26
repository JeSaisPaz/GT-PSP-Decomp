/* GT PSP EBOOT 0x00127758 - jump thunk to 0x0012774c */
#include "c1_core.h"

extern void ext_0012774c(u32);

void core_thunks_00127758(u32 value1)
{
    ext_0012774c(value1);
    return;
}
