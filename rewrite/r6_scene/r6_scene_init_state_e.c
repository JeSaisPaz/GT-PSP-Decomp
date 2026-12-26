/* GT PSP EBOOT 0x003015ec - initialise the state object with float 1 at +4. */
#include "r6_scene.h"

void r6_scene_init_state_e(R6SceneInitE *self)
{
    self->field_04 = 1.0f;
    self->field_1c = 0;
    self->field_0c = 0;
    self->field_08 = 0;
    self->field_00 = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
}
