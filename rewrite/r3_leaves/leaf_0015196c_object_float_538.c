/* GT PSP EBOOT 0x0015196c - float at +0x538 of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_0015196c_object_float_538(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->field_538;
}
