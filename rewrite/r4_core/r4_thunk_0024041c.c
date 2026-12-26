/* GT PSP EBOOT 0x0024041c - jump thunk to 0x002403e0. */
#include "r4_core.h"

u32 r4_tgt_002403e0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0024041c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002403e0(a0, a1, a2, a3);
}
