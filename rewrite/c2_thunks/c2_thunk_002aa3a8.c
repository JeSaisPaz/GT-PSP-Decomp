/* GT PSP EBOOT 0x002aa3a8 - jump thunk to 0x002aa21c. */
#include "c2_thunks.h"

u32 c2_thunk_002aa3a8(void * p0, void * p1)
{
    return c2_thunk_target_002aa21c(p0, p1);
}
