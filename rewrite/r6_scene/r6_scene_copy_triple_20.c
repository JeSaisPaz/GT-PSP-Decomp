/* GT PSP EBOOT 0x002f03d0 - copy three floats from src to +0x20. */
#include "r6_scene.h"

void r6_scene_copy_triple_20(R6SceneVecObj *self, const float *src)
{
    self->field_20 = src[0];
    self->field_24 = src[1];
    self->field_28 = src[2];
}
