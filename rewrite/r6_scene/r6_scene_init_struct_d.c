/* GT PSP EBOOT 0x0031a97c - initialise the small counter record. */
#include "r6_scene.h"

void r6_scene_init_struct_d(R6SceneRec10D *self)
{
    self->field_0d = 1;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
}
