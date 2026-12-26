/* GT PSP EBOOT 0x0032b5ac - test whether the signed index is below the +0x8f8 limit. */
#include "r6_scene.h"

u32 r6_scene_big8f8_in_range(R6SceneBig8f8 *self, s32 index)
{
    if (index < 0 || self->field_8f8 <= index)
        return 0;
    return 1;
}
