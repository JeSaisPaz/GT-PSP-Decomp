/* GT PSP EBOOT 0x001524FC - float at +0x720 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_001524fc_owner_float_720(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_720;
}
