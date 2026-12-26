/* GT PSP EBOOT 0x002f030c - write the float triple at +0x20. */
#include "r6_scene.h"

void r6_scene_set_triple_20(R6SceneVecObj *self, float a, float b, float c)
{
    self->field_20 = a;
    self->field_24 = b;
    self->field_28 = c;
}
