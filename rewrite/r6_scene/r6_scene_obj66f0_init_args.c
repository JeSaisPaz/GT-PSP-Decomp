/* GT PSP EBOOT 0x003276a4 - initialise the 0x4d66f0 object with three words. */
#include "r6_scene.h"

void r6_scene_obj66f0_init_args(R6SceneObj66f0 *self, u32 a, u32 b, u32 c)
{
    GT_STORE_P(self->vtbl, (const void *)r6_scene_vtable_004d66f0);
    self->field_04 = a;
    self->field_08 = b;
    self->field_0c = c;
    self->field_18 = 0;
    self->field_10 = 0;
    self->field_14 = 0;
}
