/* GT PSP EBOOT 0x0015123c - float at +0x0 of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_0015123c_object_float_0(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_00;
}
