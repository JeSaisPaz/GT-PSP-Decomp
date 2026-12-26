/* GT PSP EBOOT 0x003114c0 - jump thunk to 0x00331254. */
#include "c2_thunks.h"

void c2_thunk_003114c0(u32 p0)
{
    c2_thunk_target_00331254(p0);
    return;
}
