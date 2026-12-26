/* GT PSP EBOOT 0x003194dc - set word +8 and clear word +0. */
#include "r6_scene.h"

void r6_scene_set_8_zero_0(R6SceneThreePtr *self, u32 value)
{
    self->field_08 = value;
    GT_STORE_P(self->ptr , 0);
}
