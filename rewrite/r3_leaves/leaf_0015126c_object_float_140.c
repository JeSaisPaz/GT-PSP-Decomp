/* GT PSP EBOOT 0x0015126c - float at +0x140 of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_0015126c_object_float_140(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_140;
}
