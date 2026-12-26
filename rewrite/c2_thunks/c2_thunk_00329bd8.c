/* GT PSP EBOOT 0x00329bd8 - jump thunk to 0x004770f8. */
#include "c2_thunks.h"

u32 c2_thunk_00329bd8(u32 type)
{
    return c2_thunk_target_004770f8(type);
}
