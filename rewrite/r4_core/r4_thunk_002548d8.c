/* GT PSP EBOOT 0x002548d8 - jump thunk to 0x002548cc. */
#include "r4_core.h"

u32 r4_tgt_002548cc(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002548d8(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_002548cc(a0, a1, a2, a3);
}
