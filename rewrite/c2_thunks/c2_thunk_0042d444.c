/* GT PSP EBOOT 0x0042d444 - jump thunk to 0x0029e8dc. */
#include "c2_thunks.h"

u64 c2_thunk_0042d444(void * p0)
{
    return c2_thunk_target_0029e8dc(p0);
}
