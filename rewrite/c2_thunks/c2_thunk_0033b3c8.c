/* GT PSP EBOOT 0x0033b3c8 - jump thunk to 0x0033b360. */
#include "c2_thunks.h"

u32 c2_thunk_0033b3c8(u32 p0)
{
    return c2_thunk_target_0033b360(p0);
}
