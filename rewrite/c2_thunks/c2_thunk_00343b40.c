/* GT PSP EBOOT 0x00343b40 - jump thunk to 0x00343b28. */
#include "c2_thunks.h"

u32 c2_thunk_00343b40(void * p0, void * p1)
{
    return c2_thunk_target_00343b28(p0, p1);
}
