/* GT PSP EBOOT 0x0031bd24 - store the pointer and clear the other two words. */
#include "r6_scene.h"

void r6_scene_set_vptr_and_zeros(R6SceneThreePtr *self, const void *value)
{
    GT_STORE_P(self->ptr , value);
    self->field_08 = 0;
    self->field_04 = 0;
}
