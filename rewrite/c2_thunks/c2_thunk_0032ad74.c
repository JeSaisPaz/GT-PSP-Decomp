/* GT PSP EBOOT 0x0032ad74 - jump thunk to 0x004771d0. */
#include "c2_thunks.h"

u32 c2_thunk_0032ad74(s32 id, s32 *value)
{
    return c2_thunk_target_004771d0(id, value);
}
