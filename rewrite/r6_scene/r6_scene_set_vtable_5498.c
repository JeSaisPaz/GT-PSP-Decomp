/* GT PSP EBOOT 0x0031bd74 - set the object's vtable to 0x4d5498. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_5498(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5498);
    return GT_LOAD_P(const void, self->vtbl);
}
