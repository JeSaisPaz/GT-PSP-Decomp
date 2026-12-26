/* GT PSP EBOOT 0x00157bc4 - whether the byte at +0x11 is 1 or 2. */
#include "r3_leaves.h"

u32 leaf_00157bc4_is_byte11_one_or_two(R3GearProfile *self)
{
    return (u8)(self->mode_11 - 1u) < 2u ? 1u : 0u;
}
