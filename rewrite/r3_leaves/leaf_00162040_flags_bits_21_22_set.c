/* GT PSP EBOOT 0x00162040 - set bits 21..22 of flags +0xE0 from the low two bits of value. */
#include "r3_leaves.h"

void leaf_00162040_flags_bits_21_22_set(R3SceneNode *self, u32 value)
{
    self->flags_e0 = (self->flags_e0 & ~0x00600000u) | ((value & 3u) << 21);
}
