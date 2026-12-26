/* GT PSP EBOOT 0x001e9838 - assign a new object built by 0x001e97e8. */
#include "r4_core.h"

void r4_tgt_001e97e8(void *a0, u32 a1, u32 a2, u32 a3);
void r4_tail2_00257ad8(void *out, u32 slot);
u32 r4_tail1_002579ec(void *slot);

u32 r4_assign_make_001e9838(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 slot;
    r4_tgt_001e97e8(&slot, a1, a2, a3);
    if (out != &slot)
        r4_tail2_00257ad8(out, slot);
    return r4_tail1_002579ec(&slot);
}
