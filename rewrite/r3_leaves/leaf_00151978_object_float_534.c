/* GT PSP EBOOT 0x00151978 - float at +0x534 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_00151978_object_float_534(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->throttle_534;
}
