/* GT PSP EBOOT 0x002d4308 - initialise the curve table's timing fields. */
#include "r6_scene.h"

void r6_scene_init_curve_fields(R6SceneCurveTable *self, u32 value)
{
    self->field_2c = 200;
    self->field_34 = 1.0f;
    self->field_40 = value;
    self->field_44 = 0;
    self->field_30 = 0;
    self->field_38 = 1.0f;
    self->field_3c = 0;
}
