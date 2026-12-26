/* GT PSP EBOOT 0x002d2d28 - initialise the 0x30-byte init object variant. */
#include "r6_scene.h"

void r6_scene_init_obj_b(R6SceneInitObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d2f28);
    self->field_30 = 1.0f;
    self->field_34 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1c = 0;
    self->field_1d = 0;
    self->field_1e = 0;
    self->field_1f = 0;
    self->field_20 = 0;
    self->field_21 = 0;
    self->field_22 = 0;
    self->field_23 = 0;
    self->field_24 = 0;
    self->field_26 = 0;
    self->field_28 = 0;
    self->field_2c = 0;
}
