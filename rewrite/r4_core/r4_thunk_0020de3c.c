/* GT PSP EBOOT 0x0020de3c - jump thunk to 0x0020de30. */
#include "r4_core.h"

u32 r4_tgt_0020de30(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0020de3c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0020de30(a0, a1, a2, a3);
}
