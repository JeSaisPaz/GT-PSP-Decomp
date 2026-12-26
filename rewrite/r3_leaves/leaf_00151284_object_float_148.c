/* GT PSP EBOOT 0x00151284 - float at +0x148 of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_00151284_object_float_148(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_148;
}
