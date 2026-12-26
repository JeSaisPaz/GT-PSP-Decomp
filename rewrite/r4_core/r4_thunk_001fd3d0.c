/* GT PSP EBOOT 0x001fd3d0 - jump thunk to 0x00165190. */
#include "r4_core.h"

u32 r4_tgt_00165190(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fd3d0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00165190(a0, a1, a2, a3);
}
