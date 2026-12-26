/* GT PSP EBOOT 0x002d3ca0 - initialise object variant D. */
#include "r6_scene.h"

void r6_scene_init_d(R6SceneInitD *self)
{
    self->field_04 = 0xff;
    self->field_08 = 1.0f;
    self->field_0c = 0;
    self->field_05 = 0xff;
}
