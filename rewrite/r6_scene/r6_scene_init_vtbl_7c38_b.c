/* GT PSP EBOOT 0x00309df0 - set vtable 0x4d3c38 and forward self+4 to 0x324be0. */
#include "r6_scene.h"

void r6_scene_init_vtbl_7c38_b(R6SceneVtblObjPlus *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d3c38);
    r6_scene_fn_00324be0();
}
