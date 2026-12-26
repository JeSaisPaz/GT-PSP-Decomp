/* GT PSP EBOOT 0x0031ab40 - increment word +4. */
#include "r6_scene.h"

u32 r6_scene_increment_004(R6SceneWords5 *self)
{
    return self->field_04++;
}
