/* GT PSP EBOOT 0x00264ce0 - jump thunk to 0x00264cd4. */
#include "c2_thunks.h"

u32 c2_thunk_00264ce0(void)
{
    return c2_thunk_target_00264cd4();
}
