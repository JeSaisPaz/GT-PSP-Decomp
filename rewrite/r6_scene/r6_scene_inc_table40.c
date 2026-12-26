/* GT PSP EBOOT 0x0032340c - increment the first word of entry +0x40. */
#include "r6_scene.h"

void r6_scene_inc_table40(R6SceneItemTable40 *self, u32 index)
{
    GT_LOAD_P(R6SceneItem16, self->field_40)[index].word[0]++;
}
