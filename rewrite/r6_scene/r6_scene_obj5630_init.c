/* GT PSP EBOOT 0x00322a80 - initialise the 0x4d5630 object. */
#include "r6_scene.h"

void r6_scene_obj5630_init(R6SceneObj5630 *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5630);
    self->field_10 = 0;
    self->field_28 = 0;
    self->field_24 = 0;
}
