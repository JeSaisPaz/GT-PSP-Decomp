/* GT PSP EBOOT 0x001f9ab0 - jump thunk to 0x00272ab4. */
#include "r4_core.h"

u32 r4_tgt_00272ab4(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001f9ab0(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00272ab4(a0, a1, a2, a3);
}
