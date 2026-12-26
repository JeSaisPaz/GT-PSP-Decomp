/* GT PSP EBOOT 0x00317bec - copy word +0xc to +4 and word +0x10 to +8. */
#include "r6_scene.h"

void r6_scene_copy_0c_to_4(R6SceneWords5 *self)
{
    self->field_04 = self->field_0c;
    self->field_08 = self->field_10;
}
