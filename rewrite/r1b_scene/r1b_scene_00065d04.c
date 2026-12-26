/* GT PSP EBOOT 0x00065d04 - scene block set field +0x34 */
#include "r1b_scene.h"

SceneTexSetData *scene_host_set_field_34(R1bSceneHost *self, u32 value)
{
    return ext_00066f24(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, value);
}
