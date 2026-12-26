/* GT PSP EBOOT 0x002a8470 - jump thunk to 0x002a8464. */
#include "c2_thunks.h"

u32 c2_thunk_002a8470(void)
{
    return c2_thunk_target_002a8464();
}
