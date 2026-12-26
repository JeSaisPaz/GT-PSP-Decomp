/* GT PSP EBOOT 0x0024109c - assign a new object built by 0x00240ccc. */
#include "r4_core.h"

void r4_tgt_00240ccc(void *a0, u32 a1, u32 a2, u32 a3);
void r4_tail2_00257ad8(void *out, u32 slot);
u32 r4_tail1_002579ec(void *slot);

u32 r4_assign_make_0024109c(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 slot;
    r4_tgt_00240ccc(&slot, a1, a2, a3);
    if (out != &slot)
        r4_tail2_00257ad8(out, slot);
    return r4_tail1_002579ec(&slot);
}
