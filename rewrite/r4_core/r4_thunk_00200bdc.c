/* GT PSP EBOOT 0x00200bdc - jump thunk to 0x00200bd0. */
#include "r4_core.h"

u32 r4_tgt_00200bd0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00200bdc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00200bd0(a0, a1, a2, a3);
}
