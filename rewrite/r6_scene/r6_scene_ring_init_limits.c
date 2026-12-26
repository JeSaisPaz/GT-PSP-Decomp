/* GT PSP EBOOT 0x00320d6c - set ring limit halfword and clear counters. */
#include "r6_scene.h"

void r6_scene_ring_init_limits(R6SceneRingBuf *self)
{
    self->field_20 = 0xfff0;
    self->field_0c = 0;
    self->field_04 = 0;
    self->field_08 = 0;
}
