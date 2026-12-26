/* GT PSP EBOOT 0x00377b64 - jump thunk to 0x00331fd8. */
#include "c2_thunks.h"

u32 c2_thunk_00377b64(void * p0, void * p1)
{
    return c2_thunk_target_00331fd8(p0, p1);
}
