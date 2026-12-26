/* GT PSP EBOOT 0x0028e1a8 - jump thunk to 0x0028e19c. */
#include "c2_thunks.h"

u32 c2_thunk_0028e1a8(void)
{
    return c2_thunk_target_0028e19c();
}
