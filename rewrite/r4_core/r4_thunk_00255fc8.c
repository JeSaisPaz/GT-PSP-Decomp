/* GT PSP EBOOT 0x00255fc8 - jump thunk to 0x00255fbc. */
#include "r4_core.h"

u32 r4_tgt_00255fbc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00255fc8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00255fbc(a0, a1, a2, a3);
}
