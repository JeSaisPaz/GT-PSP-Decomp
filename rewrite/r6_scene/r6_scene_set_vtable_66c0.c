/* GT PSP EBOOT 0x003270a8 - set the object's vtable to 0x4d66c0. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_66c0(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d66c0);
    return GT_LOAD_P(const void, self->vtbl);
}
