/* GT PSP EBOOT 0x002cf7f8 - read one word of the table at +0x24. */
#include "r6_scene.h"

u32 r6_scene_table_word(R6SceneWordTable *self, s32 index)
{
    return GT_LOAD_P(u32, self->table)[index];
}
