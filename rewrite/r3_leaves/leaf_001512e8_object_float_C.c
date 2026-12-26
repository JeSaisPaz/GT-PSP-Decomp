/* GT PSP EBOOT 0x001512e8 - float at +0xC of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_001512e8_object_float_C(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_0C;
}
