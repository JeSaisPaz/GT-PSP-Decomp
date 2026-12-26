/* GT PSP EBOOT 0x002f0054 - set word +8 and clear word +4. */
#include "r6_scene.h"

void r6_scene_set_pair_zero(R6ScenePair2 *self, u32 value)
{
    self->field_08 = value;
    self->field_04 = 0;
}
