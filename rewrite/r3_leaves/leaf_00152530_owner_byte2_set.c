/* GT PSP EBOOT 0x00152530 - whether the byte at +2 of the object at +0x8 is non-zero. */
#include "r3_leaves.h"

u32 leaf_00152530_owner_byte2_set(R3CarHolder *self)
{
    return GT_LOAD_P(R3CarPhysics, self->car)->byte_02 != 0u ? 1u : 0u;
}
