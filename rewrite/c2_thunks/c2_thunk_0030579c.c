/* GT PSP EBOOT 0x0030579c - jump thunk to 0x00305314. */
#include "c2_thunks.h"

u32 c2_thunk_0030579c(void)
{
    return c2_thunk_target_00305314();
}
