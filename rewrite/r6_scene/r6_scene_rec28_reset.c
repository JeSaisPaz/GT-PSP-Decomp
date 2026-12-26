/* GT PSP EBOOT 0x0033067c - reset a ten-word record to zero with -1 sentinels. */
#include "r6_scene.h"

void r6_scene_rec28_reset(R6SceneRec28 *self)
{
    self->field_24 = 0xffffffffu;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0xffffffffu;
    self->field_1c = 0xffffffffu;
    self->field_20 = 0;
}
