/* GT PSP EBOOT 0x00276d98 - jump thunk to 0x00276d8c. */
#include "c2_thunks.h"

u32 c2_thunk_00276d98(void)
{
    return c2_thunk_target_00276d8c();
}
