/* GT PSP EBOOT 0x002ad304 - jump thunk to 0x002ad2f8. */
#include "c2_thunks.h"

u32 c2_thunk_002ad304(void)
{
    return c2_thunk_target_002ad2f8();
}
