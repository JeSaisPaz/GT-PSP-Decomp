/* GT PSP EBOOT 0x0030706c - clear the seven-word object. */
#include "r6_scene.h"

void r6_scene_clear_obj_7words(R6SceneSevenWords *self)
{
    self->word_18 = 0;
    self->word_00 = 0;
    self->word_04 = 0;
    self->byte_08 = 0;
    self->word_0c = 0;
    self->word_10 = 0;
    self->word_14 = 0;
}
