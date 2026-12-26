/* GT PSP EBOOT 0x00065e84 - scene block field +0x48 nonzero */
#include "r1b_scene.h"

u32 scene_host_field_48_nonzero(R1bSceneHost *self, u32 index)
{
    return scene_texset_array_48_at(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, index) != 0u;
}
