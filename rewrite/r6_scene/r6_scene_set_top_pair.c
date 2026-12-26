/* GT PSP EBOOT 0x0032533c - store the two words at +0x20 and +0x24. */
#include "r6_scene.h"

void r6_scene_set_top_pair(R6SceneTwoWords20 *self, u32 unused, u32 a, u32 b)
{
    (void)unused;
    self->field_24 = b;
    self->field_20 = a;
}
