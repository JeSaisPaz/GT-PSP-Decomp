/* GT PSP EBOOT 0x00320d84 - set the write cursor and span end. */
#include "r6_scene.h"

void r6_scene_ring_set_span(R6SceneRingBuf *self, u32 a, u32 b)
{
    self->field_0c = b + a;
    self->field_08 = a;
}
