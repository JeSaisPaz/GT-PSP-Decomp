/* GT PSP EBOOT 0x00157ba4 - whether the byte at +0x11 is 1. */
#include "r3_leaves.h"

u32 leaf_00157ba4_is_byte11_one(R3GearProfile *self)
{
    return self->mode_11 == 1u ? 1u : 0u;
}
