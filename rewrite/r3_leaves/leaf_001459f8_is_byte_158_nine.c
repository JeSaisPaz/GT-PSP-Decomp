/* GT PSP EBOOT 0x001459f8 - whether the byte at +0x158 is 9. */
#include "r3_leaves.h"

u32 leaf_001459f8_is_byte_158_nine(R3CarSetup *self)
{
    return self->byte_158 == 9u ? 1u : 0u;
}
