/* GT PSP EBOOT 0x00151990 - whether the float at +0x538 of the car state is positive. */
#include "r3_leaves.h"

u32 leaf_00151990_owner_climb_positive(R3LeafOwner *self)
{
    return 0.0f < GT_LOAD_P(R3CarPhysics, self->owner)->field_538 ? 1u : 0u;
}
