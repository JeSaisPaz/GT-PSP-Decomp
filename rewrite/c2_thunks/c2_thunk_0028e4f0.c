/* GT PSP EBOOT 0x0028e4f0 - jump thunk to 0x002780d8. */
#include "c2_thunks.h"

u32 c2_thunk_0028e4f0(void * p0, void * p1)
{
    return c2_thunk_target_002780d8(p0, p1);
}
