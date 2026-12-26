/* GT PSP EBOOT 0x00320a8c - advance the read cursor and add to the used count. */
#include "r6_scene.h"

u32 r6_scene_ring_advance_read(R6SceneRingBuf *self, s32 count)
{
    u32 pos = self->field_04 + (u32)count;

    if (self->field_18 <= pos)
        pos -= self->field_18;
    self->field_04 = pos;
    self->field_0c += count;
    return pos;
}
