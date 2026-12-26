/* GT PSP EBOOT 0x00065d28 - scene block set field +0x7c */
#include "r1b_scene.h"

SceneTexSetData *scene_host_set_field_7c(R1bSceneHost *self, u32 value)
{
    return ext_00067074(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, value);
}
