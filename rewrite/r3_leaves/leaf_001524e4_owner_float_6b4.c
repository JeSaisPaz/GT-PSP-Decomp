/* GT PSP EBOOT 0x001524E4 - float at +0x6B4 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_001524e4_owner_float_6b4(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_6B4;
}
