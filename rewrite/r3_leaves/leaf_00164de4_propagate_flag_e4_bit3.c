/* GT PSP EBOOT 0x00164de4 - move bit 3 of flags +0xE4 to bit 4 and return bit 3. */
#include "r3_leaves.h"

u32 leaf_00164de4_propagate_flag_e4_bit3(R3SceneNode *self)
{
    u32 flags = self->flags_e4;
    u32 bit3 = (flags >> 3) & 1u;
    self->flags_e4 = (flags & ~0x18u) | (bit3 << 4);
    return bit3;
}
