/* GT PSP EBOOT 0x00281454 - jump thunk to 0x00281448. */
#include "c2_thunks.h"

u32 c2_thunk_00281454(void)
{
    return c2_thunk_target_00281448();
}
