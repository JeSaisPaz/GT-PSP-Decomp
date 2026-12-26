/* GT PSP EBOOT 0x00277c88 - jump thunk to 0x00277c7c. */
#include "c2_thunks.h"

u32 c2_thunk_00277c88(void)
{
    return c2_thunk_target_00277c7c();
}
