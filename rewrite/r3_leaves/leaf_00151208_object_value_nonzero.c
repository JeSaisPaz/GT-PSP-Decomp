/* GT PSP EBOOT 0x00151208 - 0 when spec+0x26C is 0.0, else 1 (NaN gives 1). */
#include "r3_leaves.h"

u32 leaf_00151208_object_value_nonzero(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_26C == 0.0f ? 0u : 1u;
}
