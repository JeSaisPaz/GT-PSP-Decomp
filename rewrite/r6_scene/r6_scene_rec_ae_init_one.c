/* GT PSP EBOOT 0x0032add4 - initialise the record with one and two args. */
#include "r6_scene.h"

void r6_scene_rec_ae_init_one(R6SceneRecAE *self, u32 a)
{
    self->field_10 = 0xffffffffu;
    self->field_00 = 1;
    self->field_08 = a;
    self->field_04 = 0;
    self->field_0c = 0xffffffffu;
}
