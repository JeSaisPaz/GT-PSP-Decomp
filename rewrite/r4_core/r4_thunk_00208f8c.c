/* GT PSP EBOOT 0x00208f8c - jump thunk to 0x00208f80. */
#include "r4_core.h"

u32 r4_tgt_00208f80(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00208f8c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00208f80(a0, a1, a2, a3);
}
