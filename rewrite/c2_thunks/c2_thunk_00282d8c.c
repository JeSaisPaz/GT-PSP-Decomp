/* GT PSP EBOOT 0x00282d8c - jump thunk to 0x00282d80. */
#include "c2_thunks.h"

u32 c2_thunk_00282d8c(void)
{
    return c2_thunk_target_00282d80();
}
