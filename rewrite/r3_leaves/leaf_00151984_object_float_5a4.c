/* GT PSP EBOOT 0x00151984 - float at +0x5A4 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_00151984_object_float_5a4(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_5A4;
}
