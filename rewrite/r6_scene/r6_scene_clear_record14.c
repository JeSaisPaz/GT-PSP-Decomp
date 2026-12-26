/* GT PSP EBOOT 0x00318920 - clear the four-field record. */
#include "r6_scene.h"

void r6_scene_clear_record14(R6SceneRec10 *self)
{
    self->field_0c = 0;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
}
