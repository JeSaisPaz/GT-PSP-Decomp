/* GT PSP EBOOT 0x0028c368 - jump thunk to 0x0028c35c. */
#include "c2_thunks.h"

u32 c2_thunk_0028c368(void)
{
    return c2_thunk_target_0028c35c();
}
