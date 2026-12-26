/* GT PSP EBOOT 0x00280c98 - jump thunk to 0x00280c8c. */
#include "c2_thunks.h"

u32 c2_thunk_00280c98(void)
{
    return c2_thunk_target_00280c8c();
}
