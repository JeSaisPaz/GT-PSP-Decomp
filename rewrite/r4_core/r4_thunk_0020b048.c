/* GT PSP EBOOT 0x0020b048 - jump thunk to 0x0020b03c. */
#include "r4_core.h"

u32 r4_tgt_0020b03c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0020b048(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0020b03c(a0, a1, a2, a3);
}
