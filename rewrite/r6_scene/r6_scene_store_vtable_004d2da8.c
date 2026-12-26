/* GT PSP EBOOT 0x002d014c - set the vtable to 0x4d2da8 and forward self to 0x2d0430. */
#include "r6_scene.h"

u32 r6_scene_store_vtable_004d2da8(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d2da8);
    return r6_scene_fn_002d0430(self);
}
