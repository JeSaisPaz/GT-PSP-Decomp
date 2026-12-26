/* GT PSP EBOOT 0x002cfcfc - add a delta to every non-null word except +4. */
#include "r6_scene.h"

void r6_scene_relocate_words(R6SceneWord8 *self, u32 delta)
{
    if (delta == 0)
        return;
    if (self->word_00 != 0)
        self->word_00 += delta;
    if (self->word_08 != 0)
        self->word_08 += delta;
    if (self->word_0c != 0)
        self->word_0c += delta;
    if (self->word_10 != 0)
        self->word_10 += delta;
    if (self->word_14 != 0)
        self->word_14 += delta;
    if (self->word_18 != 0)
        self->word_18 += delta;
    if (self->word_1c != 0)
        self->word_1c += delta;
}
