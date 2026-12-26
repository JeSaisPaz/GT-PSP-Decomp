/* GT PSP EBOOT 0x00287f90 - jump thunk to 0x00287f84. */
#include "c2_thunks.h"

u32 c2_thunk_00287f90(void)
{
    return c2_thunk_target_00287f84();
}
