/* GT PSP EBOOT 0x002e8fe4 - address of the ring cell for index. */
#include "r6_scene.h"

u8 *r6_scene_ring_cell(R6SceneRing *self, s32 index)
{
    s32 divisor = self->field_2098;
    s32 dividend = (s32)((u32)self->field_2094 + (u32)index);
    s32 rem = dividend % divisor;

    return (u8 *)self + (u32)rem + 0x20a0u;
}
