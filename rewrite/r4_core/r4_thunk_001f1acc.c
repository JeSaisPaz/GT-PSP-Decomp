/* GT PSP EBOOT 0x001f1acc - jump thunk to 0x001f1a90. */
#include "r4_core.h"

u32 r4_tgt_001f1a90(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f1acc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f1a90(a0, a1, a2, a3);
}
