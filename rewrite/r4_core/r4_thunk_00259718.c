/* GT PSP EBOOT 0x00259718 - jump thunk to 0x0025970c. */
#include "r4_core.h"

u32 r4_tgt_0025970c(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00259718(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0025970c(a0, a1, a2, a3);
}
