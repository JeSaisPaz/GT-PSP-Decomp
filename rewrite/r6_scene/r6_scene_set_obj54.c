/* GT PSP EBOOT 0x0033a64c - store three words at +0x2c, +0x30 and +0x54. */
#include "r6_scene.h"

void r6_scene_set_obj54(R6SceneObj54 *self, u32 a, u32 b, u32 c)
{
    self->field_54 = c;
    self->field_2c = a;
    self->field_30 = b;
}
