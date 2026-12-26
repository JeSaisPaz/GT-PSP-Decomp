/* GT PSP EBOOT 0x00325348 - increment a 64-bit counter split over two words. */
#include "r6_scene.h"

void r6_scene_pair20_increment(R6SceneTwoWords20 *self)
{
    s32 low = (s32)self->field_20 + 1;

    self->field_20 = (u32)low;
    if (low == 0)
        self->field_24 = (u32)((s32)self->field_24 + 1);
}
