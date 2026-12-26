/* GT PSP EBOOT 0x0031c7a4 - store the value and clamp it into the low..high-1 range. */
#include "r6_scene.h"

void r6_scene_clamp_to_pair(R6SceneClampObj *self, s32 value)
{
    self->value = value;
    r6_scene_clamp_tail_0031c760(self);
}
