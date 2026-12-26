/* GT PSP EBOOT 0x002e8fd4 - address of the ring buffer at +0x20a0 plus field_2094. */
#include "r6_scene.h"

u8 *r6_scene_ring_base(R6SceneRing *self)
{
    return (u8 *)self + (u32)self->field_2094 + 0x20a0u;
}
