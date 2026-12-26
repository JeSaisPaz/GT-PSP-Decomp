/* GT PSP EBOOT 0x002ed2a4 - set inner->field_2bc. */
#include "r6_scene.h"

void r6_scene_inner_set_2bc(R6SceneOuter *self, u32 value)
{
    GT_LOAD_P(R6SceneInner, self->field_04)->field_2bc = value;
}
