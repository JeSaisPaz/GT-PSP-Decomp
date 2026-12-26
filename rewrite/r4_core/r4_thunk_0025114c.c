/* GT PSP EBOOT 0x0025114c - jump thunk to 0x00251140. */
#include "r4_core.h"

u32 r4_tgt_00251140(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025114c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00251140(a0, a1, a2, a3);
}
