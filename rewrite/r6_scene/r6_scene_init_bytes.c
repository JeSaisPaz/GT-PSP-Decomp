/* GT PSP EBOOT 0x002e25fc - initialise the six byte state fields. */
#include "r6_scene.h"

void r6_scene_init_bytes(R6SceneByteState *self)
{
    self->byte_05 = 0x40;
    self->byte_03 = 0x80;
    self->byte_00 = 0;
    self->byte_01 = 0;
    self->byte_02 = 0x80;
    self->byte_04 = 0x40;
}
