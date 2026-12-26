/* GT PSP EBOOT 0x002f0468 - store a float at +8. */
#include "r6_scene.h"

void r6_scene_set_vec_f08(R6SceneVecObj *self, float value)
{
    self->field_08 = value;
}
