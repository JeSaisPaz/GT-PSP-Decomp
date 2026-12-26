/* GT PSP EBOOT 0x0033b838 - clear the 0x16-byte record. */
#include "r6_scene.h"

void r6_scene_rec22_clear(R6SceneRec22 *self)
{
    self->field_00 = 0;
    self->field_02 = 0;
    self->field_04 = 0;
    self->field_06 = 0;
    self->field_08 = 0;
    self->field_0a = 0;
    self->field_0c = 0;
    self->field_0e = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_15 = 0;
}
