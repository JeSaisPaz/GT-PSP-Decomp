/* GT PSP EBOOT 0x0020bd38 - jump thunk to 0x001b6c34. */
#include "r4_core.h"

u32 r4_tgt_001b6c34(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0020bd38(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001b6c34(a0, a1, a2, a3);
}
