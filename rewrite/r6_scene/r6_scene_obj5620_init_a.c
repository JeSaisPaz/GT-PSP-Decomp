/* GT PSP EBOOT 0x003208fc - initialise the 0x4d5620 object with a set flag. */
#include "r6_scene.h"

void r6_scene_obj5620_init_a(R6SceneObj5620 *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5620);
    self->field_14 = 1;
    self->field_18 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
}
