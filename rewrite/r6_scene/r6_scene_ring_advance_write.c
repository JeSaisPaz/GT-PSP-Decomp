/* GT PSP EBOOT 0x00320a60 - advance the write cursor and reduce the used count. */
#include "r6_scene.h"

u32 r6_scene_ring_advance_write(R6SceneRingBuf *self, s32 count)
{
    u32 pos = self->field_08 + (u32)count;

    if (self->field_18 <= pos)
        pos -= self->field_18;
    self->field_08 = pos;
    self->field_0c -= count;
    return pos;
}
