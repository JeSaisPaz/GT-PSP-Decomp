/* GT PSP EBOOT 0x00297748 - jump thunk to 0x00257ab8. */
#include "c2_thunks.h"

u32 c2_thunk_00297748(void * p0, void * p1)
{
    return c2_thunk_target_00257ab8(p0, p1);
}
