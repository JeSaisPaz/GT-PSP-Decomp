/* GT PSP EBOOT 0x00251884 - jump thunk to 0x00251878. */
#include "r4_core.h"

u32 r4_tgt_00251878(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00251884(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00251878(a0, a1, a2, a3);
}
