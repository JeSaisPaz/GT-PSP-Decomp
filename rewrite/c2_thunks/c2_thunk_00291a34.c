/* GT PSP EBOOT 0x00291a34 - jump thunk to 0x00291a28. */
#include "c2_thunks.h"

u32 c2_thunk_00291a34(void)
{
    return c2_thunk_target_00291a28();
}
