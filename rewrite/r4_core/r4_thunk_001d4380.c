/* GT PSP EBOOT 0x001d4380 - jump thunk to 0x001d4374. */
#include "r4_core.h"

u32 r4_tgt_001d4374(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001d4380(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001d4374(a0, a1, a2, a3);
}
