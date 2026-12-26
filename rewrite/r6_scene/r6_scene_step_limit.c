/* GT PSP EBOOT 0x002f9524 - lower the signed limit when index+1 is smaller. */
#include "r6_scene.h"

void r6_scene_step_limit(R6SceneStepObj *self, s32 limit)
{
    s32 next = (s32)((u32)limit + 1u);

    if (next < (s32)self->field_e6)
        self->field_e6 = (s16)next;
}
