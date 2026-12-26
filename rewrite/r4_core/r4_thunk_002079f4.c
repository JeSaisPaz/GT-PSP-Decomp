/* GT PSP EBOOT 0x002079f4 - jump thunk to 0x002079b8. */
#include "r4_core.h"

u32 r4_tgt_002079b8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002079f4(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002079b8(a0, a1, a2, a3);
}
