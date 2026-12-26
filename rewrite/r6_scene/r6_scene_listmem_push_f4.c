/* GT PSP EBOOT 0x003273f8 - initialise and push the object on the 0x5733f4 list. */
#include "r6_scene.h"

void r6_scene_listmem_push_f4(R6SceneListMem *self)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d66c0);
    GT_STORE_P(self->self , self);
    GT_STORE_P(self->next , (R6SceneListMem *)GT_LOAD_P(void, r6_scene_global_005733f4));
    GT_STORE_P(r6_scene_global_005733f4 , (void *)&self->next);
}
