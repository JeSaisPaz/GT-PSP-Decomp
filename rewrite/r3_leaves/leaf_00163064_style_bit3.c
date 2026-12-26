/* GT PSP EBOOT 0x00163064 - style flags bits at shift 3 mask 1, else 1 (0 for bit4 mask3). */
#include "r3_leaves.h"

u32 leaf_00163064_style_bit3(R3LeafAllowed *self)
{
    u32 without = 1;
    u32 result = without;
    if (r3_fn_00162174(self) != 0u)
        result = (GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 >> 3) & 1u;
    return result;
}
