/* GT PSP EBOOT 0x00330db8 - jump thunk to 0x00330d24. */
#include "c2_thunks.h"

u32 c2_thunk_00330db8(void * p0)
{
    return c2_thunk_target_00330d24(p0);
}
