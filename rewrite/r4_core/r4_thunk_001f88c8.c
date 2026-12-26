/* GT PSP EBOOT 0x001f88c8 - jump thunk to 0x001f88bc. */
#include "r4_core.h"

u32 r4_tgt_001f88bc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f88c8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001f88bc(a0, a1, a2, a3);
}
