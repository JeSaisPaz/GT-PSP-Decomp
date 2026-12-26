/* GT PSP EBOOT 0x002b0a50 - jump thunk to 0x002b0a44. */
#include "c2_thunks.h"

u32 c2_thunk_002b0a50(void)
{
    return c2_thunk_target_002b0a44();
}
