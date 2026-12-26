/* GT PSP EBOOT 0x0031bd44 - set vtable 0x4d5498 and clear two words. */
#include "r6_scene.h"

void r6_scene_init_vtable_5498_and_zeros(R6SceneThreePtr *self)
{
    GT_STORE_P(self->ptr , (const void *)r6_scene_vtable_004d5498);
    self->field_08 = 0;
    self->field_04 = 0;
}
