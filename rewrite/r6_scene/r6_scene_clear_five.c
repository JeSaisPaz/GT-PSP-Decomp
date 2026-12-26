/* GT PSP EBOOT 0x002d92ac - clear the five words of the object. */
#include "r6_scene.h"

void r6_scene_clear_five(R6SceneFiveWords *self)
{
    self->word_10 = 0;
    self->word_00 = 0;
    self->word_04 = 0;
    self->word_08 = 0;
    self->word_0c = 0;
}
