/* GT PSP EBOOT 0x002aa320 - jump thunk to 0x002aa204. */
#include "c2_thunks.h"

u32 c2_thunk_002aa320(void * p0, void * p1)
{
    return c2_thunk_target_002aa204(p0, p1);
}
