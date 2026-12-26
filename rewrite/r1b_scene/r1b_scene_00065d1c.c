/* GT PSP EBOOT 0x00065d1c - scene block set field +0x44 */
#include "r1b_scene.h"

SceneTexSetData *scene_host_set_field_44(R1bSceneHost *self, u32 value)
{
    return ext_00066f3c(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, value);
}
