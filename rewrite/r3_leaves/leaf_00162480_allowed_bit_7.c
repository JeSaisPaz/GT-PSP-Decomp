/* GT PSP EBOOT 0x00162480 - set bit 7 of the allowed object's flags at +0x30. */
#include "r3_leaves.h"

void leaf_00162480_allowed_bit_7(R3LeafAllowed *self, u32 on)
{
    u32 flags;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    flags = (flags & ~(1u << 7)) | ((on & 1u) << 7);
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
