/* GT PSP EBOOT 0x0030843c - return word +0x38 of the held object, or zero. */
#include "r6_scene.h"

u32 r6_scene_holder_get(R6SceneHolder8 *self)
{
    if (GT_LOAD_P(R6SceneValue38, self->field_08) != 0)
        return GT_LOAD_P(R6SceneValue38, self->field_08)->field_38;
    return 0;
}
