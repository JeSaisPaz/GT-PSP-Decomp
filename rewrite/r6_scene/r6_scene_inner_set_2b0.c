/* GT PSP EBOOT 0x002ed254 - set inner->field_2b0 and clear its byte field_310. */
#include "r6_scene.h"

void r6_scene_inner_set_2b0(R6SceneOuter *self, u32 value)
{
    R6SceneInner *inner = GT_LOAD_P(R6SceneInner, self->field_04);

    inner->field_2b0 = value;
    inner->field_310 = 0;
}
