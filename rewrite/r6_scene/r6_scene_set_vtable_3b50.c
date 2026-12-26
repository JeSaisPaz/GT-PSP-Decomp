/* GT PSP EBOOT 0x003081d8 - set the object's vtable to 0x4d3b50. */
#include "r6_scene.h"

const void *r6_scene_set_vtable_3b50(R6SceneVtblObj *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d3b50);
    return GT_LOAD_P(const void, self->vtbl);
}
