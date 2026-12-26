/* GT PSP EBOOT 0x002ed2d0 - set the three tag bytes individually. */
#include "r6_scene.h"

void r6_scene_inner_set_tag3v(R6SceneOuter *self, u32 a, u32 b, u32 c)
{
    R6SceneInner *inner = GT_LOAD_P(R6SceneInner, self->field_04);

    inner->field_311 = (u8)a;
    inner->field_312 = (u8)b;
    inner->field_313 = (u8)c;
}
