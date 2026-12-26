/* GT PSP EBOOT 0x001ed724 - jump thunk to 0x001ed6e8. */
#include "r4_core.h"

u32 r4_tgt_001ed6e8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001ed724(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001ed6e8(a0, a1, a2, a3);
}
