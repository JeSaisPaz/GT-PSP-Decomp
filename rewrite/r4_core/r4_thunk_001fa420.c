/* GT PSP EBOOT 0x001fa420 - jump thunk to 0x001fa414. */
#include "r4_core.h"

u32 r4_tgt_001fa414(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001fa420(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001fa414(a0, a1, a2, a3);
}
