/* GT PSP EBOOT 0x001f20f0 - jump thunk to 0x001f20e4. */
#include "r4_core.h"

u32 r4_tgt_001f20e4(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f20f0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f20e4(a0, a1, a2, a3);
}
