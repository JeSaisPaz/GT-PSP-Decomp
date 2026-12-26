/* GT PSP EBOOT 0x001627b8 - set field shift 2 mask 1 of the allowed object's flags if changed. */
#include "r3_leaves.h"

void leaf_001627b8_allowed_field_2_1(R3LeafAllowed *self, u32 value_in)
{
    u32 value = value_in & 0xFFu;
    u32 flags, old;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    old = (flags >> 2) & 1u;
    if (old == value)
        return;
    flags = (flags & ~(1u << 2)) | ((value & 1u) << 2);
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
