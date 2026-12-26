/* GT PSP EBOOT 0x002e0120 - convert count to float, scale and truncate to int. */
#include "r6_scene.h"

s32 r6_scene_scale_trunc(R6SceneScaler *self, s32 count, float scale)
{
    float value = (float)count;

    value = value * self->field_50;
    value = value * scale;
    return (s32)value;
}
