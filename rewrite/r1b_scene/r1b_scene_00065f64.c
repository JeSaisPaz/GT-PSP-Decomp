/* GT PSP EBOOT 0x00065f64 - scene block halfword at +0x330 */
#include "r1b_scene.h"

SceneTexSetData *scene_host_set_halfword_330(R1bSceneHost *self, u32 index, u32 value_word)
{
    u16 value = (u16) value_word;
    return scene_texset_set_field_330(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, index, value);
}
