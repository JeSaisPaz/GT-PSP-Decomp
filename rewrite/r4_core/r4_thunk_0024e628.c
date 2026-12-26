/* GT PSP EBOOT 0x0024e628 - jump thunk to 0x0024e61c. */
#include "r4_core.h"

u32 r4_tgt_0024e61c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0024e628(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0024e61c(a0, a1, a2, a3);
}
