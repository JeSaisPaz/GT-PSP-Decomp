/* GT PSP EBOOT 0x0033b8c0 - copy six packed bytes into the record tail at +0x10. */
#include "r6_scene.h"

void r6_scene_rec22_set_tail(R6SceneRec22 *self, const R6ScenePacked6 *src)
{
    self->field_10 = (u32)src->bytes[0] |
                     ((u32)src->bytes[1] << 8) |
                     ((u32)src->bytes[2] << 16) |
                     ((u32)src->bytes[3] << 24);
    self->field_14 = src->bytes[4];
    self->field_15 = src->bytes[5];
}
