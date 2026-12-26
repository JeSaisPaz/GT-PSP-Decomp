/* GT PSP EBOOT 0x0024ea98 - jump thunk to 0x002780e8. */
#include "r4_core.h"

u32 r4_tgt_002780e8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0024ea98(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002780e8(a0, a1, a2, a3);
}
