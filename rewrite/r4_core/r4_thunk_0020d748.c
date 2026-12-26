/* GT PSP EBOOT 0x0020d748 - jump thunk to 0x0020d70c. */
#include "r4_core.h"

u32 r4_tgt_0020d70c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0020d748(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0020d70c(a0, a1, a2, a3);
}
