/* GT PSP EBOOT 0x002ed274 - set inner->field_2b4. */
#include "r6_scene.h"

void r6_scene_inner_set_2b4(R6SceneOuter *self, u32 value)
{
    GT_LOAD_P(R6SceneInner, self->field_04)->field_2b4 = value;
}
