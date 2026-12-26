/* GT PSP EBOOT 0x002f6404 - store the float pair at +0x20/+0x24. */
#include "r6_scene.h"

void r6_scene_set_float_pair_20(R6SceneVecObj *self, float x, float y)
{
    self->field_24 = y;
    self->field_20 = x;
}
