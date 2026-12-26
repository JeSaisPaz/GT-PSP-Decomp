/* GT PSP EBOOT 0x00151380 - whether the byte at +0xF of the object at +0x8 is non-zero. */
#include "r3_leaves.h"

u32 leaf_00151380_owner_flag_f(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_0F != 0u ? 1u : 0u;
}
