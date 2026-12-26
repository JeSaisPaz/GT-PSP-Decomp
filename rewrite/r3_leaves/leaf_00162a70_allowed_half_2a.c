/* GT PSP EBOOT 0x00162a70 - set signed halfword at allowed object's +0x2a if changed. */
#include "r3_leaves.h"

void leaf_00162a70_allowed_half_2a(R3LeafAllowed *self, u32 value)
{
    s32 old;
    if (r3_fn_00162174(self) == 0u)
        return;
    old = (s32)GT_LOAD_P(R3AllowedTarget, self->object)->field_2A;
    if ((u32)old == value)
        return;
    GT_LOAD_P(R3AllowedTarget, self->object)->field_2A = (s16)value;
    self->flags_e4 = self->flags_e4 | 4u;
}
