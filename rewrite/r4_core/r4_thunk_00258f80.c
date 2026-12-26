/* GT PSP EBOOT 0x00258f80 - jump thunk to 0x00258f74. */
#include "r4_core.h"

u32 r4_tgt_00258f74(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00258f80(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00258f74(a0, a1, a2, a3);
}
