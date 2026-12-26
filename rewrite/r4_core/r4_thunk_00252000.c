/* GT PSP EBOOT 0x00252000 - jump thunk to 0x00257ab8. */
#include "r4_core.h"

u32 r4_tgt_00257ab8(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00252000(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00257ab8(a0, a1, a2, a3);
}
