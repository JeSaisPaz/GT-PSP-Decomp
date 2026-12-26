/* GT PSP EBOOT 0x00217318 - jump thunk to 0x002172dc. */
#include "r4_core.h"

u32 r4_tgt_002172dc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00217318(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002172dc(a0, a1, a2, a3);
}
