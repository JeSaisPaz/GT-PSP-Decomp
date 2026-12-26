/* GT PSP EBOOT 0x00323428 - increment the first word of entry +0x48. */
#include "r6_scene.h"

void r6_scene_inc_table48(R6SceneItemTable40 *self, u32 index)
{
    GT_LOAD_P(R6SceneItem16, self->field_48)[index].word[0]++;
}
