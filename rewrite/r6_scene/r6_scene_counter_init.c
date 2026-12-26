/* GT PSP EBOOT 0x00317b00 - initialise the counter object. */
#include "r6_scene.h"

void r6_scene_counter_init(R6SceneCounterObj *self)
{
    self->field_48 = 0x411a;
    self->field_4c = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_00 = 2;
    self->field_0c = 1;
    self->field_04 = 1;
    self->field_08 = 0;
    self->field_10 = 0;
    self->field_14 = 0;
}
