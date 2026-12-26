/* GT PSP EBOOT 0x0031c80c - difference between word +8 and word +4. */
#include "r6_scene.h"

s32 r6_scene_diff_08_04(R6SceneClampObj *self)
{
    return self->high - self->low;
}
