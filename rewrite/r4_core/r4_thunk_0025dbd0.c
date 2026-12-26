/* GT PSP EBOOT 0x0025dbd0 - jump thunk to 0x00272ac4. */
#include "r4_core.h"

u32 r4_tgt_00272ac4(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025dbd0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00272ac4(a0, a1, a2, a3);
}
