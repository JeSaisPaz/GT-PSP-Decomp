/* GT PSP EBOOT 0x00280f28 - jump thunk to 0x00272ac4. */
#include "c2_thunks.h"

u32 c2_thunk_00280f28(void * p0, void * p1)
{
    return c2_thunk_target_00272ac4(p0, p1);
}
