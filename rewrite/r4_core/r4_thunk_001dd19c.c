/* GT PSP EBOOT 0x001dd19c - jump thunk to 0x0020415c. */
#include "r4_core.h"

u32 r4_tgt_0020415c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001dd19c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0020415c(a0, a1, a2, a3);
}
