/* GT PSP EBOOT 0x0031a11c - set the object's vtable to 0x4d5370. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_5370(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5370);
    return GT_LOAD_P(const void, self->vtbl);
}
