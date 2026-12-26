/* GT PSP EBOOT 0x00065ecc - scene block word at +0x58 */
#include "r1b_scene.h"

u32 scene_host_field_58_at(R1bSceneHost *self, u32 index)
{
    return scene_texset_array_58_at(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, index);
}
