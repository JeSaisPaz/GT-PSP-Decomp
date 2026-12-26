/* GT PSP EBOOT 0x001e0d54 - jump thunk to 0x001e0d18. */
#include "r4_core.h"

u32 r4_tgt_001e0d18(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001e0d54(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001e0d18(a0, a1, a2, a3);
}
