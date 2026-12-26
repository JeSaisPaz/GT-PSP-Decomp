/* GT PSP EBOOT 0x002ab4bc - jump thunk to 0x002ab4b0. */
#include "c2_thunks.h"

u32 c2_thunk_002ab4bc(void)
{
    return c2_thunk_target_002ab4b0();
}
