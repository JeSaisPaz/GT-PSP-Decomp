/* GT PSP EBOOT 0x002f0458 - store a float at +4. */
#include "r6_scene.h"

void r6_scene_set_vec_f04(R6SceneVecObj *self, float value)
{
    self->field_04 = value;
}
