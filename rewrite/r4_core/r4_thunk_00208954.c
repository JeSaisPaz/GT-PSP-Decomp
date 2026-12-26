/* GT PSP EBOOT 0x00208954 - jump thunk to 0x00208918. */
#include "r4_core.h"

u32 r4_tgt_00208918(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00208954(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00208918(a0, a1, a2, a3);
}
