/* GT PSP EBOOT 0x001d1b6c - jump thunk to 0x001d1b30. */
#include "r4_core.h"

u32 r4_tgt_001d1b30(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001d1b6c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001d1b30(a0, a1, a2, a3);
}
