/* GT PSP EBOOT 0x00317c8c - copy word +8 to +4. */
#include "r6_scene.h"

void r6_scene_copy_08_to_04(R6SceneWords5 *self)
{
    self->field_04 = self->field_08;
}
