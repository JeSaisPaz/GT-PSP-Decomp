/* GT PSP EBOOT 0x0033a714 - clear the counter object fields. */
#include "r6_scene.h"

void r6_scene_clear_a714(R6SceneObjA714 *self)
{
    self->field_14 = 0;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_09 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
}
