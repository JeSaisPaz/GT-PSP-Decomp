/* GT PSP EBOOT 0x00320ab8 - address of the item at the write cursor plus count. */
#include "r6_scene.h"

u8 *r6_scene_ring_addr_base(R6SceneRingBuf *self, s32 count)
{
    u32 pos = self->field_08 + (u32)count;

    if (self->field_18 <= pos)
        pos -= self->field_18;
    return GT_LOAD_P(u8, self->field_10) + (s32) (pos * self->field_14);
}
