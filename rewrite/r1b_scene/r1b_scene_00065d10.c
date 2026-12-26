/* GT PSP EBOOT 0x00065d10 - scene block set field +0x6c */
#include "r1b_scene.h"

SceneTexSetData *scene_host_set_field_6c(R1bSceneHost *self, u32 value)
{
    return ext_00067098(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, value);
}
