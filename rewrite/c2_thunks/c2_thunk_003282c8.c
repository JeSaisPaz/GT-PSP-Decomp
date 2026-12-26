/* GT PSP EBOOT 0x003282c8 - jump thunk to 0x00330db8. */
#include "c2_thunks.h"

u32 c2_thunk_003282c8(void * p0)
{
    return c2_thunk_target_00330db8(p0);
}
