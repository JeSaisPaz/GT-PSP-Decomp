/* GT PSP EBOOT 0x00151960 - float at +0x530 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_00151960_object_float_530(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_530;
}
