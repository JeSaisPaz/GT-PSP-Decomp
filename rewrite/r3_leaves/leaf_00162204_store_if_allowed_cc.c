/* GT PSP EBOOT 0x00162204 - store value at allowed object's +0x20 when 0x00162174 permits. */
#include "r3_leaves.h"

void leaf_00162204_store_if_allowed_cc(float value, R3LeafAllowed *self)
{
    if (r3_fn_00162174(self) == 0u)
        return;
    GT_LOAD_P(R3AllowedTarget, self->object)->value_20 = value;
    self->flags_e4 = self->flags_e4 | 4u;
}
