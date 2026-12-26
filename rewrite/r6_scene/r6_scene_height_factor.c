/* GT PSP EBOOT 0x002ce3e4 - normalise (x, y) and scale by the object's heights. */
#include "r6_scene.h"

float r6_scene_height_factor(R6SceneScale *self, float x, float y)
{
    float xx = x * x;
    float yy = y * y;
    float scale;
    float norm;

    yy = yy * 4.0f;
    norm = __builtin_sqrtf(xx + yy);
    norm = x * (1.0f / norm);
    if (norm < 0.0f)
        norm = 0.0f;
    scale = self->field_258 * self->field_25c;
    return norm * scale;
}
