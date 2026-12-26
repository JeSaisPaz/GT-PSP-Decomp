/* GT PSP EBOOT 0x00322c84 - initialise the six halfword record. */
#include "r6_scene.h"

void r6_scene_rec16_init(R6SceneRec16 *self, u16 value)
{
    self->field_04 = value;
    self->field_0a = 0xffff;
    self->field_0e = 0;
    self->field_00 = 0;
    self->field_06 = 0xffff;
    self->field_08 = 0xffff;
    self->field_0c = 0;
}
