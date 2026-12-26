/* GT PSP EBOOT 0x0035d708 - jump thunk to 0x0035d674. */
#include "c2_thunks.h"

u32 c2_thunk_0035d708(void * p0)
{
    return c2_thunk_target_0035d674(p0);
}
