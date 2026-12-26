/* GT PSP EBOOT 0x002084f8 - jump thunk to 0x002084bc. */
#include "r4_core.h"

u32 r4_tgt_002084bc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002084f8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002084bc(a0, a1, a2, a3);
}
