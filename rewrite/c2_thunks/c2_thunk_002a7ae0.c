/* GT PSP EBOOT 0x002a7ae0 - jump thunk to 0x002a7ad4. */
#include "c2_thunks.h"

u32 c2_thunk_002a7ae0(void)
{
    return c2_thunk_target_002a7ad4();
}
