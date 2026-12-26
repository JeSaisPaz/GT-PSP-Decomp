/* GT PSP EBOOT 0x001524F0 - float at +0x6BC of the car state at +0x8. */
#include "r3_leaves.h"

float leaf_001524f0_owner_float_6bc(R3LeafOwner *self)
{
    return GT_LOAD_P(R3CarPhysics, self->owner)->value_6BC;
}
