/* GT PSP EBOOT 0x0027c2cc - jump thunk to 0x0025941c. */
#include "c2_thunks.h"

u32 c2_thunk_0027c2cc(void *a0, void *a1, void *a2, void *a3)
{
    return c2_thunk_target_0025941c(a0, a1, a2, a3);
}
