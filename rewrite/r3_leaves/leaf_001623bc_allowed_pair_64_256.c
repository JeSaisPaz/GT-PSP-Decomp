/* GT PSP EBOOT 0x001623bc - set bits 64/256 (or clear 256) of the allowed object's flags. */
#include "r3_leaves.h"

void leaf_001623bc_allowed_pair_64_256(R3LeafAllowed *self, u32 on)
{
    u32 on_byte = on & 0xFFu;
    u32 flags;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    if (on_byte != 0u) {
        flags = flags | 64u;
        flags = flags | 256u;
    } else {
        flags = flags & ~256u;
    }
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
