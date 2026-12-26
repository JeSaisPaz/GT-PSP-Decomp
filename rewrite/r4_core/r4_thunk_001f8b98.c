/* GT PSP EBOOT 0x001f8b98 - jump thunk to 0x001b6c44. */
#include "r4_core.h"

u32 r4_tgt_001b6c44(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f8b98(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001b6c44(a0, a1, a2, a3);
}
