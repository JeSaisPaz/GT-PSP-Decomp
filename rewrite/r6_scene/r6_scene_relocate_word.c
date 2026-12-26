/* GT PSP EBOOT 0x002cfcdc - add a delta to the non-null word at +0. */
#include "r6_scene.h"

void r6_scene_relocate_word(R6SceneWord1 *self, u32 delta)
{
    if (delta != 0 && self->word_00 != 0)
        self->word_00 += delta;
}
