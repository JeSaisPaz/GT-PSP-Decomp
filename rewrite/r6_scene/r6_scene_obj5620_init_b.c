/* GT PSP EBOOT 0x00320954 - initialise the 0x4d5620 object with three values. */
#include "r6_scene.h"

void r6_scene_obj5620_init_b(R6SceneObj5620 *self, u32 a, u32 b, u32 c)
{
    self->field_18 = c;
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5620);
    self->field_10 = a;
    self->field_14 = b;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
}
