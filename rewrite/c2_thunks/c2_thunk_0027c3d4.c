/* GT PSP EBOOT 0x0027c3d4 - jump thunk to 0x0027c3c8. */
#include "c2_thunks.h"

u32 c2_thunk_0027c3d4(void)
{
    return c2_thunk_target_0027c3c8();
}
