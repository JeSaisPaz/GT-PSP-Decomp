/* GT PSP EBOOT 0x00327654 - initialise the 0x4d66f0 object. */
#include "r6_scene.h"

void r6_scene_obj66f0_init(R6SceneObj66f0 *self)
{
    GT_STORE_P(self->vtbl, (const void *)r6_scene_vtable_004d66f0);
    self->field_18 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_10 = 0;
    self->field_14 = 0;
}
