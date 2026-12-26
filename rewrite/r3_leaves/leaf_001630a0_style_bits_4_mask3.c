/* GT PSP EBOOT 0x001630a0 - style flags bits at shift 4 mask 3, else 1 (0 for bit4 mask3). */
#include "r3_leaves.h"

u32 leaf_001630a0_style_bits_4_mask3(R3LeafAllowed *self)
{
    u32 without = 0;
    u32 result = without;
    if (r3_fn_00162174(self) != 0u)
        result = (GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 >> 4) & 3u;
    return result;
}
