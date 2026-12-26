/* GT PSP EBOOT 0x002ed2b0 - set the three tag bytes to the low byte of value. */
#include "r6_scene.h"

void r6_scene_inner_set_tag3(R6SceneOuter *self, u32 value)
{
    R6SceneInner *inner = GT_LOAD_P(R6SceneInner, self->field_04);
    u8 byte = (u8)value;

    inner->field_311 = byte;
    inner->field_312 = byte;
    inner->field_313 = byte;
}
