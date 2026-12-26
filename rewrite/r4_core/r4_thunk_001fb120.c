/* GT PSP EBOOT 0x001fb120 - jump thunk to 0x00161854. */
#include "r4_core.h"

u32 r4_tgt_00161854(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fb120(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00161854(a0, a1, a2, a3);
}
