/* GT PSP EBOOT 0x002cf9e4 - read one word of the table at +0x1c, or 0. */
#include "r6_scene.h"

u32 r6_scene_pointer_word(R6ScenePointerTable *self, u32 index)
{
    if ((s32)index < 0 || index >= self->count)
        return 0;
    return GT_LOAD_P(u32, self->words)[index];
}
