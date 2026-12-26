/* GT PSP EBOOT 0x00304420 - set the vtable at 0x004d39f8 and return it. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_d(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , r6_scene_vtable_004d39f8);
    return GT_LOAD_P(const void, self->vtbl);
}
