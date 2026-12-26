/* GT PSP EBOOT 0x0027cb54 - jump thunk to 0x00272ab4. */
#include "c2_thunks.h"

u32 c2_thunk_0027cb54(void * p0, void * p1)
{
    return c2_thunk_target_00272ab4(p0, p1);
}
