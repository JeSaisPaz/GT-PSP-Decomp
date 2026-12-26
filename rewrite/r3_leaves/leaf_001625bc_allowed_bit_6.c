/* GT PSP EBOOT 0x001625bc - set bit 6 of the allowed object's flags at +0x30. */
#include "r3_leaves.h"

void leaf_001625bc_allowed_bit_6(R3LeafAllowed *self, u32 on)
{
    u32 flags;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    flags = (flags & ~(1u << 6)) | ((on & 1u) << 6);
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
