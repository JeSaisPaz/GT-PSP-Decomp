/* GT PSP EBOOT 0x002f03b4 - copy three floats from src to +0x14. */
#include "r6_scene.h"

void r6_scene_copy_triple_14(R6SceneVecObj *self, const float *src)
{
    self->field_14 = src[0];
    self->field_18 = src[1];
    self->field_1c = src[2];
}
