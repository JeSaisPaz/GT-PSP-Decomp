/* GT PSP EBOOT 0x00320cf0 - free count ahead of the read cursor. */
#include "r6_scene.h"

s32 r6_scene_ring_free_read(R6SceneRingBuf *self)
{
    u32 size = self->field_18;
    s32 free = (s32)(size - (u32)self->field_0c);
    u32 sum = (u32)free + self->field_04;

    if (size < sum)
        free -= (s32)(sum - size);
    return free;
}
