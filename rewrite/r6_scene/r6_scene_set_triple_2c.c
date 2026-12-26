/* GT PSP EBOOT 0x002f02fc - write the float triple at +0x2c. */
#include "r6_scene.h"

void r6_scene_set_triple_2c(R6SceneVecObj *self, float a, float b, float c)
{
    self->field_2c = a;
    self->field_30 = b;
    self->field_34 = c;
}
