/* GT PSP EBOOT 0x0027cedc - jump thunk to 0x0027ced0. */
#include "c2_thunks.h"

u32 c2_thunk_0027cedc(void)
{
    return c2_thunk_target_0027ced0();
}
