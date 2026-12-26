/* GT PSP EBOOT 0x00305320 - clear the eleven words at +0xd4..+0xfc. */
#include "r6_scene.h"

void r6_scene_clear_block(R6SceneClearBlock *self)
{
    self->field_d4 = 0;
    self->field_fc = 0;
    self->field_d8 = 0;
    self->field_dc = 0;
    self->field_e0 = 0;
    self->field_e4 = 0;
    self->field_e8 = 0;
    self->field_ec = 0;
    self->field_f0 = 0;
    self->field_f4 = 0;
    self->field_f8 = 0;
}
