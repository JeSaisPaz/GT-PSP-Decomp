/* GT PSP EBOOT 0x001524D8 - float at +0x6B8 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_001524d8_owner_float_6b8(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_6B8;
}
