/* GT PSP EBOOT 0x0024f224 - jump thunk to 0x0024eab0. */
#include "r4_core.h"

u32 r4_tgt_0024eab0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0024f224(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0024eab0(a0, a1, a2, a3);
}
