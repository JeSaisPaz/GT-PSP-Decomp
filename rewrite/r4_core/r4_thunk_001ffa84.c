/* GT PSP EBOOT 0x001ffa84 - jump thunk to 0x001ffa78. */
#include "r4_core.h"

u32 r4_tgt_001ffa78(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001ffa84(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001ffa78(a0, a1, a2, a3);
}
