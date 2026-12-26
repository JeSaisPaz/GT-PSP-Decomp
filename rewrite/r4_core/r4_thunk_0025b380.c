/* GT PSP EBOOT 0x0025b380 - jump thunk to 0x0025b374. */
#include "r4_core.h"

u32 r4_tgt_0025b374(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025b380(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0025b374(a0, a1, a2, a3);
}
