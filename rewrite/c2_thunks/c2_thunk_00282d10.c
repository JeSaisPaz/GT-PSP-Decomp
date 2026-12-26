/* GT PSP EBOOT 0x00282d10 - jump thunk to 0x0025941c. */
#include "c2_thunks.h"

u32 c2_thunk_00282d10(void *a0, void *a1, void *a2, void *a3)
{
    return c2_thunk_target_0025941c(a0, a1, a2, a3);
}
