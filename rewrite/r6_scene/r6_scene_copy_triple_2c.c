/* GT PSP EBOOT 0x002f03ec - copy three floats from src to +0x2c. */
#include "r6_scene.h"

void r6_scene_copy_triple_2c(R6SceneVecObj *self, const float *src)
{
    self->field_2c = src[0];
    self->field_30 = src[1];
    self->field_34 = src[2];
}
