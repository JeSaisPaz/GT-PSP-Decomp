/* GT PSP EBOOT 0x002d3314 - initialise object variant C. */
#include "r6_scene.h"

void r6_scene_init_c(R6SceneInitC *self)
{
    self->field_00 = 1.0f;
    self->field_10 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
}
