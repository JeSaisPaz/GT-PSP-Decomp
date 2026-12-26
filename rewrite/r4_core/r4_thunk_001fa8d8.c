/* GT PSP EBOOT 0x001fa8d8 - jump thunk to 0x00209868. */
#include "r4_core.h"

u32 r4_tgt_00209868(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fa8d8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00209868(a0, a1, a2, a3);
}
