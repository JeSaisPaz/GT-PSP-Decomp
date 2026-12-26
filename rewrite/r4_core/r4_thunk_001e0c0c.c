/* GT PSP EBOOT 0x001e0c0c - jump thunk to 0x001fa2d8. */
#include "r4_core.h"

u32 r4_tgt_001fa2d8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001e0c0c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001fa2d8(a0, a1, a2, a3);
}
