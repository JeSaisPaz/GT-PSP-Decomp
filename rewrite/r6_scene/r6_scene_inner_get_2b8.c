/* GT PSP EBOOT 0x002ed280 - read inner->field_2b8. */
#include "r6_scene.h"

u32 r6_scene_inner_get_2b8(R6SceneOuter *self)
{
    return GT_LOAD_P(R6SceneInner, self->field_04)->field_2b8;
}
