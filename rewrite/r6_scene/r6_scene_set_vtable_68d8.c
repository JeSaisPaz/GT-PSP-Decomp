/* GT PSP EBOOT 0x00333710 - initialise the 0x4d68d8 object. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_68d8(R6SceneFourWords *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d68d8);
    self->field_0c = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    return GT_LOAD_P(const void, self->vtbl);
}
