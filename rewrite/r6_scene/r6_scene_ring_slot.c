/* GT PSP EBOOT 0x002e8fa4 - ring slot remaining span after index. */
#include "r6_scene.h"

s32 r6_scene_ring_slot(R6SceneRing *self, s32 index)
{
    s32 divisor = self->field_2098;
    s32 dividend = (s32)((u32)self->field_2094 + (u32)index);
    s32 rem = dividend % divisor;
    s32 value = (s32)((u32)divisor - (u32)rem);
    s32 remaining = (s32)((u32)self->field_209c - (u32)index);

    return value < remaining ? value : remaining;
}
