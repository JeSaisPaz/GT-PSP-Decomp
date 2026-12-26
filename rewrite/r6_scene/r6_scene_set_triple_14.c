/* GT PSP EBOOT 0x002f031c - write the float triple at +0x14. */
#include "r6_scene.h"

void r6_scene_set_triple_14(R6SceneVecObj *self, float a, float b, float c)
{
    self->field_14 = a;
    self->field_18 = b;
    self->field_1c = c;
}
