/* GT PSP EBOOT 0x002d001c - initialise the callback state record. */
#include "r6_scene.h"

void r6_scene_init_callback(R6SceneCallback *self, u32 value, u32 flags)
{
    self->field_04 = (u8)flags;
    self->field_05 = 0;
    self->field_14 = value;
    self->field_1c = 0;
    self->field_06 = 0xefff;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_18 = 0;
}
