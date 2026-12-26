/* GT PSP EBOOT 0x001d1e8c - jump thunk to 0x00161854. */
#include "r4_core.h"

u32 r4_tgt_00161854(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001d1e8c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00161854(a0, a1, a2, a3);
}
