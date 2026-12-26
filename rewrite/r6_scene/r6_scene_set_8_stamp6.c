/* GT PSP EBOOT 0x003195b0 - set word +8 and stamp word +0 with 6. */
#include "r6_scene.h"

void r6_scene_set_8_stamp6(R6SceneThreePtr *self, u32 value)
{
    self->field_08 = value;
    GT_STORE_P(self->ptr , (const void *)6);
}
