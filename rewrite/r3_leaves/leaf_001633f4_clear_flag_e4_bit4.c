/* GT PSP EBOOT 0x001633f4 - clear bit 4 of flags +0xE4 and return the old bit. */
#include "r3_leaves.h"

u32 leaf_001633f4_clear_flag_e4_bit4(R3SceneNode *self)
{
    u32 flags = self->flags_e4;
    self->flags_e4 = flags & ~0x10u;
    return (flags >> 4) & 1u;
}
