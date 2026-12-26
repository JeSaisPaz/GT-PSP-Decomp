/* GT PSP EBOOT 0x002d1590 - initialise object variant A. */
#include "r6_scene.h"

void r6_scene_init_a(R6SceneInitA *self)
{
    self->field_10 = 0xffffffffu;
    GT_STORE_P(self->vtbl , r6_scene_vtable_004d2e90);
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
}
