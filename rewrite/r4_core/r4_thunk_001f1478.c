/* GT PSP EBOOT 0x001f1478 - jump thunk to 0x001f143c. */
#include "r4_core.h"

u32 r4_tgt_001f143c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f1478(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f143c(a0, a1, a2, a3);
}
