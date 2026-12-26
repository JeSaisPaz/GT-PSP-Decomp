/* GT PSP EBOOT 0x00305264 - clear ten consecutive words. */
#include "r6_scene.h"

void r6_scene_clear_ten_words(R6SceneTenWords *self)
{
    self->word[9] = 0;
    self->word[0] = 0;
    self->word[1] = 0;
    self->word[2] = 0;
    self->word[3] = 0;
    self->word[4] = 0;
    self->word[5] = 0;
    self->word[6] = 0;
    self->word[7] = 0;
    self->word[8] = 0;
}
