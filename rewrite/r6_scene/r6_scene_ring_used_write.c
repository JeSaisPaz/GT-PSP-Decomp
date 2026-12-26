/* GT PSP EBOOT 0x00320ae8 - currently used count. */
#include "r6_scene.h"

s32 r6_scene_ring_used_write(R6SceneRingBuf *self)
{
    s32 used = self->field_0c;
    u32 sum = (u32)used + self->field_08;

    if (self->field_18 < sum)
        used -= (s32)(sum - self->field_18);
    return used;
}
