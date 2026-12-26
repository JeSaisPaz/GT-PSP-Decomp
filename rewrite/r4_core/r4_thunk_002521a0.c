/* GT PSP EBOOT 0x002521a0 - jump thunk to 0x00251fec. */
#include "r4_core.h"

u32 r4_tgt_00251fec(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002521a0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00251fec(a0, a1, a2, a3);
}
