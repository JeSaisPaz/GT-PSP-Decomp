/* GT PSP EBOOT 0x0031a364 - initialise and push the object on the 0x5733e4 list. */
#include "r6_scene.h"

void r6_scene_listmem_push_5360(R6SceneListMemX *self, u32 value)
{
    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d5360);
    GT_STORE_P(self->self , self);
    GT_STORE_P(self->next , (R6SceneListMemX *)GT_LOAD_P(void, r6_scene_global_005733e4));
    GT_STORE_P(r6_scene_global_005733e4 , (void *)&self->next);
    self->field_0c = value;
}
