/* GT PSP EBOOT 0x003efbf8 - jump thunk to 0x0029e920. */
#include "c2_thunks.h"

u32 c2_thunk_003efbf8(void * p0)
{
    return c2_thunk_target_0029e920(p0);
}
