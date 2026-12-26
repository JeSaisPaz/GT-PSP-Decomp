/* GT PSP EBOOT 0x002ccfac - initialise an eight-word state block to unit scales. */
#include "r6_scene.h"

void r6_scene_init_state8(R6SceneState8 *self)
{
    self->field_1c = 1.0f;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 1.0f;
    self->field_0c = 0;
    self->field_10 = 1.0f;
    self->field_14 = 1.0f;
    self->field_18 = 1.0f;
}
