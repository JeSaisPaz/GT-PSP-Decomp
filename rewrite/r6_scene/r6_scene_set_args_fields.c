/* GT PSP EBOOT 0x002f63f0 - store four argument words into the object. */
#include "r6_scene.h"

void r6_scene_set_args_fields(R6SceneArgsObj *self, u32 a, u32 b, u32 c, u32 d)
{
    self->field_1c = d;
    self->field_10 = a;
    self->field_14 = b;
    self->field_18 = c;
}
