/* GT PSP EBOOT 0x002c64a4 - jump thunk to 0x002c6460. */
#include "c2_thunks.h"

u32 c2_thunk_002c64a4(void * p0)
{
    return c2_thunk_target_002c6460(p0);
}
