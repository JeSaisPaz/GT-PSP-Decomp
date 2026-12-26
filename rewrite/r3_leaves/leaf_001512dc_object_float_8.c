/* GT PSP EBOOT 0x001512dc - float at +0x8 of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_001512dc_object_float_8(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_08;
}
