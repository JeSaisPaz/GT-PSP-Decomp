/* GT PSP EBOOT 0x00304840 - set the vtable, clear ten words and 16 pairs, and clear byte +0xac. */
#include "r6_scene.h"

void r6_scene_pair_init(R6ScenePairInitObj *self)
{
    u32 i;

    GT_STORE_P(self->vtbl , (const void *)r6_scene_vtable_004d39f8);
    for (i = 0; i < 10; i++)
        self->field_04[i] = 0;
    for (i = 0; i < 16; i++) {
        GT_STORE_P(self->slot[i].fn , 0);
        self->slot[i].arg = 0;
    }
    self->field_ac = 0;
}
