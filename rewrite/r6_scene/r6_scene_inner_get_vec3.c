/* GT PSP EBOOT 0x002ed308 - copy the inner float triple to out[0..2]. */
#include "r6_scene.h"

void r6_scene_inner_get_vec3(R6SceneOuter *self, float *out)
{
    R6SceneInner *inner = GT_LOAD_P(R6SceneInner, self->field_04);

    out[0] = inner->field_314;
    out[1] = inner->field_318;
    out[2] = inner->field_31c;
}
