/* GT PSP EBOOT 0x0033a900 - jump thunk to 0x0033a8b4. */
#include "c2_thunks.h"

void c2_thunk_0033a900(u32 p0)
{
    c2_thunk_target_0033a8b4(p0);
    return;
}
