/* GT PSP EBOOT 0x002d15ec - initialise object variant B. */
#include "r6_scene.h"

void r6_scene_init_b(R6SceneInitB *self)
{
    self->field_10 = 0xffffffffu;
    self->field_20 = 1.0f;
    self->field_24 = 0;
    self->field_00 = 0;
    self->field_04 = 0xffffffffu;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_14 = 0;
    self->field_18 = 1.0f;
    self->field_1c = 1.0f;
}
