/* GT PSP EBOOT 0x002ed060 - jump thunk to 0x003510e0. */
#include "c2_thunks.h"

u32 c2_thunk_002ed060(u32 p0)
{
    return c2_thunk_target_003510e0(p0);
}
