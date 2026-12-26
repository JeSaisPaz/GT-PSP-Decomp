/* GT PSP EBOOT 0x001fbc94 - jump thunk to 0x0020bd20. */
#include "r4_core.h"

u32 r4_tgt_0020bd20(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fbc94(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0020bd20(a0, a1, a2, a3);
}
