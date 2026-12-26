/* GT PSP EBOOT 0x002d3df8 - set the object's vtable to 0x4d2fc8 and return. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_e(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d2fc8);
    return GT_LOAD_P(const void, self->vtbl);
}
