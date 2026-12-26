/* GT PSP EBOOT 0x00290460 - jump thunk to 0x00290454. */
#include "c2_thunks.h"

u32 c2_thunk_00290460(void)
{
    return c2_thunk_target_00290454();
}
