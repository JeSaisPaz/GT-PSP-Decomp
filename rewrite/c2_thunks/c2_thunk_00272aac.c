/* GT PSP EBOOT 0x00272aac - jump thunk to 0x00257ab8. */
#include "c2_thunks.h"

u32 c2_thunk_00272aac(void * p0, void * p1)
{
    return c2_thunk_target_00257ab8(p0, p1);
}
