/* GT PSP EBOOT 0x002977a4 - jump thunk to 0x00297750. */
#include "c2_thunks.h"

u32 c2_thunk_002977a4(void)
{
    return c2_thunk_target_00297750();
}
