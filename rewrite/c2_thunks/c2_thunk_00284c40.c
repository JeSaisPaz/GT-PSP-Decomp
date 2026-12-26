/* GT PSP EBOOT 0x00284c40 - jump thunk to 0x00284c04. */
#include "c2_thunks.h"

u32 c2_thunk_00284c40(void)
{
    return c2_thunk_target_00284c04();
}
