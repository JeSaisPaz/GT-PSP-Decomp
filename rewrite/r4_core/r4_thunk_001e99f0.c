/* GT PSP EBOOT 0x001e99f0 - jump thunk to 0x001e99e4. */
#include "r4_core.h"

u32 r4_tgt_001e99e4(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001e99f0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001e99e4(a0, a1, a2, a3);
}
