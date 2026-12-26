/* GT PSP EBOOT 0x002f09d0 - field_38 divided by (field_28 + 1). */
#include "r6_scene.h"

float r6_scene_ratio_plus(R6SceneVecObj *self)
{
    return self->field_38 / (self->field_28 + 1.0f);
}
