/* GT PSP EBOOT 0x00265590 - jump thunk to 0x00265514. */
#include "c2_thunks.h"

u32 c2_thunk_00265590(void)
{
    return c2_thunk_target_00265514();
}
