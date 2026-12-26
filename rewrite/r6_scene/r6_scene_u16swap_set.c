/* GT PSP EBOOT 0x0033ba3c - store the byte-swapped low halfword at +2. */
#include "r6_scene.h"

void r6_scene_u16swap_set(R6SceneU16Swap *self, u32 value)
{
    u32 v = value & 0xffffu;

    self->field_02 = (u16)((v << 8) | (v >> 8));
}
