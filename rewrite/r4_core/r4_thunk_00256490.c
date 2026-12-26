/* GT PSP EBOOT 0x00256490 - jump thunk to 0x00256484. */
#include "r4_core.h"

u32 r4_tgt_00256484(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00256490(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00256484(a0, a1, a2, a3);
}
