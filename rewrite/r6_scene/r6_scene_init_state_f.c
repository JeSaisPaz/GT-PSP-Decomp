/* GT PSP EBOOT 0x002f7360 - initialise the vtable object with unit float at +0x24. */
#include "r6_scene.h"

const void *r6_scene_init_state_f(R6SceneInitF *self)
{
    GT_STORE_P(self->vtbl , r6_scene_vtable_004d3798);
    self->field_24 = 1.0f;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1c = 0;
    self->field_20 = 0;
    return GT_LOAD_P(const void, self->vtbl);
}
