/* GT PSP EBOOT 0x00308bcc - initialise the flag object with vtable 0x4d3b50. */
#include "r6_scene.h"

void r6_scene_flag_obj_init(R6SceneFlagObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d3b50);
    self->field_14 = 1;
    self->field_1c = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_15 = 0;
    self->field_16 = 0;
    self->field_18 = 0;
}
