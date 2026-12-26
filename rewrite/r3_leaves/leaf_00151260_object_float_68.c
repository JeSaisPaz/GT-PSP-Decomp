/* GT PSP EBOOT 0x00151260 - float at +0x68 of the spec at +0xC. */
#include "r3_leaves.h"

float leaf_00151260_object_float_68(R3LeafOwnerC *self)
{
    return GT_LOAD_P(R3CarSpec, self->object)->value_68;
}
