/* GT PSP EBOOT 0x001621b8 - store f12 at allowed object's +0x24 when 0x00162174 permits. */
#include "r3_leaves.h"

void leaf_001621b8_store_if_allowed_c4(float value, R3LeafAllowed *self)
{
    if (r3_fn_00162174(self) == 0u)
        return;
    GT_LOAD_P(R3AllowedTarget, self->object)->value_24 = value;
    self->flags_e4 = self->flags_e4 | 4u;
}
