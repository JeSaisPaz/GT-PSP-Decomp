/* GT PSP EBOOT 0x00157bb4 - whether the byte at +0x11 is 2. */
#include "r3_leaves.h"

u32 leaf_00157bb4_is_byte11_two(R3GearProfile *self)
{
    return self->mode_11 == 2u ? 1u : 0u;
}
