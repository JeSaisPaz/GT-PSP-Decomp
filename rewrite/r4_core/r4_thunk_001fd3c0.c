/* GT PSP EBOOT 0x001fd3c0 - jump thunk to 0x00165180. */
#include "r4_core.h"

u32 r4_tgt_00165180(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fd3c0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00165180(a0, a1, a2, a3);
}
