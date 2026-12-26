/* GT PSP EBOOT 0x001ff568 - jump thunk to 0x001ff55c. */
#include "r4_core.h"

u32 r4_tgt_001ff55c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001ff568(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001ff55c(a0, a1, a2, a3);
}
