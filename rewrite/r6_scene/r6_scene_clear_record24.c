/* GT PSP EBOOT 0x00313e84 - clear the 24-byte record. */
#include "r6_scene.h"

void r6_scene_clear_record24(R6SceneRecord24 *self)
{
    self->word[0] = 0;
    self->word[1] = 0;
    self->word[2] = 0;
    self->word[3] = 0;
    self->word[4] = 0;
    self->word[5] = 0;
}
