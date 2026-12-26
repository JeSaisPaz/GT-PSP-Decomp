/* GT PSP EBOOT 0x0032a750 - jump thunk to 0x0032a6dc. */
#include "c2_thunks.h"

u32 c2_thunk_0032a750(void)
{
    return c2_thunk_target_0032a6dc();
}
