/* GT PSP EBOOT 0x002a7fa8 - jump thunk to 0x002a7f9c. */
#include "c2_thunks.h"

u32 c2_thunk_002a7fa8(void)
{
    return c2_thunk_target_002a7f9c();
}
