/* GT PSP EBOOT 0x001fb134 - jump thunk to 0x001fb128. */
#include "r4_core.h"

u32 r4_tgt_001fb128(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fb134(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001fb128(a0, a1, a2, a3);
}
