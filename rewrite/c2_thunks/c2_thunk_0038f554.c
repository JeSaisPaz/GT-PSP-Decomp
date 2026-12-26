/* GT PSP EBOOT 0x0038f554 - jump thunk to 0x00331254. */
#include "c2_thunks.h"

void c2_thunk_0038f554(u32 p0)
{
    c2_thunk_target_00331254(p0);
    return;
}
