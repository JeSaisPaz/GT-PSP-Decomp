/* GT PSP EBOOT 0x003167fc - initialise and push the object on the 0x5733d8 list. */
#include "r6_scene.h"

void r6_scene_listmem_push_d8(R6SceneListMem *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5328);
    GT_STORE_P(self->self , self);
    GT_STORE_P(self->next , (R6SceneListMem *)GT_LOAD_P(void, r6_scene_global_005733d8));
    GT_STORE_P(r6_scene_global_005733d8 , (void *)&self->next);
}
