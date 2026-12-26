/* GT PSP EBOOT 0x001ecc2c - jump thunk to 0x001ecbf0. */
#include "r4_core.h"

u32 r4_tgt_001ecbf0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001ecc2c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001ecbf0(a0, a1, a2, a3);
}
