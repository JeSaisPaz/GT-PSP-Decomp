/* GT PSP EBOOT 0x0033ba54 - return the byte-swapped halfword at +2. */
#include "r6_scene.h"

u32 r6_scene_u16swap_get(R6SceneU16Swap *self)
{
    u16 v = self->field_02;

    return (u16) ((u16)((v << 8) | (v >> 8)));
}
