/* GT PSP EBOOT 0x002e8ebc - difference of the two ring counters. */
#include "r6_scene.h"

s32 r6_scene_ring_span(R6SceneRing *self)
{
    return (s32)((u32)self->field_2098 - (u32)self->field_209c);
}
