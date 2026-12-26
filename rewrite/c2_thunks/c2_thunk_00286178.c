/* GT PSP EBOOT 0x00286178 - jump thunk to 0x0028616c. */
#include "c2_thunks.h"

u32 c2_thunk_00286178(void)
{
    return c2_thunk_target_0028616c();
}
