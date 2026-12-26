/* GT PSP EBOOT 0x00323444 - increment the first word of entry +0x50. */
#include "r6_scene.h"

void r6_scene_inc_table50(R6SceneItemTable40 *self, u32 index)
{
    GT_LOAD_P(R6SceneItem16, self->field_50)[index].word[0]++;
}
