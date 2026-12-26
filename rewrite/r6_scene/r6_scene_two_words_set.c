/* GT PSP EBOOT 0x00316ff4 - store two words at +0x30 and +0x34. */
#include "r6_scene.h"

void r6_scene_two_words_set(R6SceneTwoWords30 *self, u32 unused, u32 a, u32 b)
{
    (void)unused;
    self->field_30 = a;
    self->field_34 = b;
}
