/* GT PSP EBOOT 0x00317c10 - clear the three-word object. */
#include "r6_scene.h"

void r6_scene_clear_three_words(R6SceneThreePtr *self)
{
    self->field_08 = 0;
    GT_STORE_P(self->ptr , 0);
    self->field_04 = 0;
}
