/* GT PSP EBOOT 0x001e8fa8 - jump thunk to 0x001e8f9c. */
#include "r4_core.h"

u32 r4_tgt_001e8f9c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001e8fa8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001e8f9c(a0, a1, a2, a3);
}
