/* GT PSP EBOOT 0x00309800 - initialise and push the object on the 0x57334c list. */
#include "r6_scene.h"

void r6_scene_listmem_push(R6SceneListMem *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d3b98);
    GT_STORE_P(self->self , self);
    GT_STORE_P(self->next , (R6SceneListMem *)GT_LOAD_P(void, r6_scene_global_0057334c));
    GT_STORE_P(r6_scene_global_0057334c , (void *)&self->next);
}
