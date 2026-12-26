/* GT PSP EBOOT 0x0027c2b4 - jump thunk to 0x0025940c. */
#include "c2_thunks.h"

u32 c2_thunk_0027c2b4(void * p0, void * p1)
{
    return c2_thunk_target_0025940c(p0, p1);
}
