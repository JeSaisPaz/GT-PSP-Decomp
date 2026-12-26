/* GT PSP EBOOT 0x001fae38 - jump thunk to 0x001fadfc. */
#include "r4_core.h"

u32 r4_tgt_001fadfc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fae38(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001fadfc(a0, a1, a2, a3);
}
