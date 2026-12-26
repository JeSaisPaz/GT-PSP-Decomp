/* GT PSP EBOOT 0x002ed2ec - write the inner float triple at +0x314. */
#include "r6_scene.h"

void r6_scene_inner_set_vec3(R6SceneOuter *self, float x, float y, float z)
{
    R6SceneInner *inner = GT_LOAD_P(R6SceneInner, self->field_04);

    inner->field_314 = x;
    inner->field_318 = y;
    inner->field_31c = z;
}
