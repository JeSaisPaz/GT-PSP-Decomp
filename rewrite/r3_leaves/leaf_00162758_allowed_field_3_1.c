/* GT PSP EBOOT 0x00162758 - set field shift 3 mask 1 of the allowed object's flags if changed. */
#include "r3_leaves.h"

void leaf_00162758_allowed_field_3_1(R3LeafAllowed *self, u32 value_in)
{
    u32 value = value_in & 0xFFu;
    u32 flags, old;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    old = (flags >> 3) & 1u;
    if (old == value)
        return;
    flags = (flags & ~(1u << 3)) | ((value & 1u) << 3);
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
