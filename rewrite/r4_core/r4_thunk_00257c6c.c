/* GT PSP EBOOT 0x00257c6c - jump thunk to 0x00277e84. */
#include "r4_core.h"

u32 r4_tgt_00277e84(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00257c6c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00277e84(a0, a1, a2, a3);
}
