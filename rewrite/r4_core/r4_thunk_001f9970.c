/* GT PSP EBOOT 0x001f9970 - jump thunk to 0x001f9934. */
#include "r4_core.h"

u32 r4_tgt_001f9934(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f9970(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f9934(a0, a1, a2, a3);
}
