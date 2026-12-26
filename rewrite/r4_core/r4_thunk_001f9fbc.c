/* GT PSP EBOOT 0x001f9fbc - jump thunk to 0x001f9f80. */
#include "r4_core.h"

u32 r4_tgt_001f9f80(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f9fbc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f9f80(a0, a1, a2, a3);
}
