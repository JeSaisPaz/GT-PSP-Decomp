/* GT PSP EBOOT 0x00255b00 - jump thunk to 0x00255af4. */
#include "r4_core.h"

u32 r4_tgt_00255af4(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00255b00(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00255af4(a0, a1, a2, a3);
}
