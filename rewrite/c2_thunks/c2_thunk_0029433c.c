/* GT PSP EBOOT 0x0029433c - jump thunk to 0x00294330. */
#include "c2_thunks.h"

u32 c2_thunk_0029433c(void)
{
    return c2_thunk_target_00294330();
}
