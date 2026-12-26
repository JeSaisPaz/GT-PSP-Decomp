/* GT PSP EBOOT 0x00151334 - float at +0x714 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_00151334_object_float_714(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_714;
}
