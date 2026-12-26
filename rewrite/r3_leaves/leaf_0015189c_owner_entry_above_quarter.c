/* GT PSP EBOOT 0x0015189c - whether the float at +0x53C of the car state is above 0.25. */
#include "r3_leaves.h"

u32 leaf_0015189c_owner_entry_above_quarter(R3LeafOwner *self)
{
    return 0.25f < GT_LOAD_P(R3CarPhysics, self->owner)->value_53C ? 1u : 0u;
}
