/* GT PSP EBOOT 0x00286800 - jump thunk to 0x002867f4. */
#include "c2_thunks.h"

u32 c2_thunk_00286800(void)
{
    return c2_thunk_target_002867f4();
}
