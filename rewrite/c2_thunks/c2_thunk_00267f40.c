/* GT PSP EBOOT 0x00267f40 - jump thunk to 0x00267f34. */
#include "c2_thunks.h"

u32 c2_thunk_00267f40(void)
{
    return c2_thunk_target_00267f34();
}
