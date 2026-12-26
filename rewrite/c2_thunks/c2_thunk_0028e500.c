/* GT PSP EBOOT 0x0028e500 - jump thunk to 0x002780e8. */
#include "c2_thunks.h"

u32 c2_thunk_0028e500(void * p0, void * p1)
{
    return c2_thunk_target_002780e8(p0, p1);
}
