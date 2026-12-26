/* GT PSP EBOOT 0x0025cbec - jump thunk to 0x0025cbb0. */
#include "r4_core.h"

u32 r4_tgt_0025cbb0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025cbec(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0025cbb0(a0, a1, a2, a3);
}
