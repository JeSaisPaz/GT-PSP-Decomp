/* GT PSP EBOOT 0x0032ae10 - initialise the record with two arguments. */
#include "r6_scene.h"

void r6_scene_rec_ae_init(R6SceneRecAE *self, u32 a, u32 b)
{
    self->field_10 = 0xffffffffu;
    self->field_00 = a;
    self->field_0c = b;
    self->field_04 = 0;
    self->field_08 = 0;
}
