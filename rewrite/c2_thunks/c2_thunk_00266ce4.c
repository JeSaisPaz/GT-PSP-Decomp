/* GT PSP EBOOT 0x00266ce4 - jump thunk to 0x00266ca8. */
#include "c2_thunks.h"

u32 c2_thunk_00266ce4(void)
{
    return c2_thunk_target_00266ca8();
}
