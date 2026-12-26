/* GT PSP EBOOT 0x0025a0c8 - assign a new object built by 0x0025a070. */
#include "r4_core.h"

void r4_tgt_0025a070(void *a0, u32 a1, u32 a2, u32 a3);
void r4_tail2_00257ad8(void *out, u32 slot);
u32 r4_tail1_002579ec(void *slot);

u32 r4_assign_make_0025a0c8(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 slot;
    r4_tgt_0025a070(&slot, a1, a2, a3);
    if (out != &slot)
        r4_tail2_00257ad8(out, slot);
    return r4_tail1_002579ec(&slot);
}
