/* GT PSP EBOOT 0x00324dcc - jump thunk to 0x003304b0. */
#include "c2_thunks.h"

u32 c2_thunk_00324dcc(u32 p0)
{
    return c2_thunk_target_003304b0(p0);
}
