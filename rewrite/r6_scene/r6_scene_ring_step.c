/* GT PSP EBOOT 0x00317c20 - advance a three-state index, skipping the excluded state. */
#include "r6_scene.h"

void r6_scene_ring_step(R6SceneTriIndex *self)
{
    s32 next;

    self->prev = self->cur;
    next = (self->cur + 1) % 3;
    self->cur = next;
    if (next == self->skip)
        self->cur = (next + 1) % 3;
}
