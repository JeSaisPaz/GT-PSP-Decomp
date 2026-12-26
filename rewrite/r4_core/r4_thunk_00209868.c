/* GT PSP EBOOT 0x00209868 - jump thunk to 0x001fd3d0. */
#include "r4_core.h"

u32 r4_tgt_001fd3d0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00209868(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001fd3d0(a0, a1, a2, a3);
}
