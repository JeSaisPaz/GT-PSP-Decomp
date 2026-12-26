/* GT PSP EBOOT 0x00065ec0 - scene block word at +0x50 */
#include "r1b_scene.h"

u32 scene_host_field_50_at(R1bSceneHost *self, u32 index)
{
    return scene_texset_array_50_at(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, index);
}
