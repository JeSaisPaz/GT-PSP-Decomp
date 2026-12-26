/* GT PSP EBOOT 0x0033a778 - store three words at +0x0c, +0x10 and +0x14. */
#include "r6_scene.h"

void r6_scene_set_obj14(R6SceneObj14 *self, u32 a, u32 b, u32 c)
{
    self->field_14 = c;
    self->field_0c = a;
    self->field_10 = b;
}
