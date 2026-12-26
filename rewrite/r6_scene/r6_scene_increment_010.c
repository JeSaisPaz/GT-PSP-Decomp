/* GT PSP EBOOT 0x00333b34 - increment word +0x10. */
#include "r6_scene.h"

u32 r6_scene_increment_010(R6SceneWords5 *self)
{
    return self->field_10++;
}
