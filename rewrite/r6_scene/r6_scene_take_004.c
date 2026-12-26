/* GT PSP EBOOT 0x003276f4 - return word +4 and clear the four words +4..+0x10. */
#include "r6_scene.h"

u32 r6_scene_take_004(R6SceneRingBuf *self)
{
    u32 value = self->field_04;

    GT_STORE_P(self->field_10 , 0);
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    return value;
}
