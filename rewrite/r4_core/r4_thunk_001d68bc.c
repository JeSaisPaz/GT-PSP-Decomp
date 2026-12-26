/* GT PSP EBOOT 0x001d68bc - jump thunk to 0x001d68b0. */
#include "r4_core.h"

u32 r4_tgt_001d68b0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001d68bc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001d68b0(a0, a1, a2, a3);
}
