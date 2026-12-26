/* GT PSP EBOOT 0x002f0470 - store a float at +0x0c. */
#include "r6_scene.h"

void r6_scene_set_vec_f0c(R6SceneVecObj *self, float value)
{
    self->field_0c = value;
}
