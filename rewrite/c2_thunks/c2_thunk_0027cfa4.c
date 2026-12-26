/* GT PSP EBOOT 0x0027cfa4 - jump thunk to 0x00272ac4. */
#include "c2_thunks.h"

u32 c2_thunk_0027cfa4(void * p0, void * p1)
{
    return c2_thunk_target_00272ac4(p0, p1);
}
