/* GT PSP EBOOT 0x001626f8 - set field shift 4 mask 3 of the allowed object's flags if changed. */
#include "r3_leaves.h"

void leaf_001626f8_allowed_field_4_3(R3LeafAllowed *self, u32 value_in)
{
    u32 value = value_in;
    u32 flags, old;
    if (r3_fn_00162174(self) == 0u)
        return;
    flags = GT_LOAD_P(R3AllowedTarget, self->object)->flags_30;
    old = (flags >> 4) & 3u;
    if (old == value)
        return;
    flags = (flags & ~(3u << 4)) | ((value & 3u) << 4);
    GT_LOAD_P(R3AllowedTarget, self->object)->flags_30 = flags;
    self->flags_e4 = self->flags_e4 | 4u;
}
