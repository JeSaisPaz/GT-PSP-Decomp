/* GT PSP EBOOT 0x002101e8 - jump thunk to 0x002101ac. */
#include "r4_core.h"

u32 r4_tgt_002101ac(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002101e8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002101ac(a0, a1, a2, a3);
}
