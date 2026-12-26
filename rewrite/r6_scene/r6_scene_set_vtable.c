/* GT PSP EBOOT 0x002d008c - set the object's vtable and return it. */
#include "r6_scene.h"

const void *r6_scene_set_vtable(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , r6_scene_vtable_004d2d38);
    return GT_LOAD_P(const void, self->vtbl);
}
