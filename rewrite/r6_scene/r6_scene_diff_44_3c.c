/* GT PSP EBOOT 0x00327a24 - difference of word +0x44 and word +0x3c. */
#include "r6_scene.h"

s32 r6_scene_diff_44_3c(R6SceneSubObj *self)
{
    return self->field_44 - self->field_3c;
}
