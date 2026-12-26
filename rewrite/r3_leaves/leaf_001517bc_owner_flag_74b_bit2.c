/* GT PSP EBOOT 0x001517bc - bit 2 of the byte at +0x74B of the object at +0x8. */
#include "r3_leaves.h"

u32 leaf_001517bc_owner_flag_74b_bit2(R3CarHolder *self)
{
    return (GT_LOAD_P(R3CarPhysics, self->car)->flags_74B >> 2) & 1u;
}
