/* GT PSP EBOOT 0x001633dc - clear bit 2 of flags +0xE4 and return the old bit. */
#include "r3_leaves.h"

u32 leaf_001633dc_clear_flag_e4_bit2(R3SceneNode *self)
{
    u32 flags = self->flags_e4;
    self->flags_e4 = flags & ~4u;
    return (flags >> 2) & 1u;
}
