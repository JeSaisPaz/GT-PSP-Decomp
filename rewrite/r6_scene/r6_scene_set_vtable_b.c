/* GT PSP EBOOT 0x002f084c - set the vtable at 0x004d32f8 and return it. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_b(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , r6_scene_vtable_004d32f8);
    return GT_LOAD_P(const void, self->vtbl);
}
