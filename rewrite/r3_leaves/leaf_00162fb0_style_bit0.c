/* GT PSP EBOOT 0x00162fb0 - style flags bits at shift 0 mask 1, else 1 (0 for bit4 mask3). */
#include "r3_leaves.h"

u32 leaf_00162fb0_style_bit0(R3LeafAllowed *self)
{
    u32 without = 1;
    u32 result = without;
    if (r3_fn_00162174(self) != 0u)
        result = (GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 >> 0) & 1u;
    return result;
}
