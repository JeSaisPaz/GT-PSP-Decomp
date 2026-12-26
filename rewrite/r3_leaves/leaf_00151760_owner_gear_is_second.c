/* GT PSP EBOOT 0x00151760 - whether the byte at +0x5F9 of the object at +0x8 is 1. */
#include "r3_leaves.h"

u32 leaf_00151760_owner_gear_is_second(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->coasting_5F9 == 1u ? 1u : 0u;
}
