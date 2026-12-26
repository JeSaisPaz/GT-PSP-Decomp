/* GT PSP EBOOT 0x0025516c - jump thunk to 0x00255160. */
#include "r4_core.h"

u32 r4_tgt_00255160(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025516c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00255160(a0, a1, a2, a3);
}
