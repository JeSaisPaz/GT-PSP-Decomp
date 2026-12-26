/* GT PSP EBOOT 0x00308208 - reset the flag object's fields. */
#include "r6_scene.h"

void r6_scene_flag_obj_reset(R6SceneFlagObj *self)
{
    self->field_14 = 1;
    self->field_18 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_15 = 0;
    self->field_16 = 0;
    self->field_1c = 0;
}
