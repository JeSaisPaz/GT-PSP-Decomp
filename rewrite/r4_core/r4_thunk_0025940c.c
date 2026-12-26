/* GT PSP EBOOT 0x0025940c - jump thunk to 0x00257ab8. */
#include "r4_core.h"

u32 r4_tgt_00257ab8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025940c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00257ab8(a0, a1, a2, a3);
}
