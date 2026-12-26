/* GT PSP EBOOT 0x002ed298 - read inner->field_2bc. */
#include "r6_scene.h"

u32 r6_scene_inner_get_2bc(R6SceneOuter *self)
{
    return GT_LOAD_P(R6SceneInner, self->field_04)->field_2bc;
}
