/* GT PSP EBOOT 0x00065ef0 - scene block pair at +0x74 */
#include "r1b_scene.h"

u32 scene_host_set_pair_74(R1bSceneHost *self, const R1bPair8 *pair)
{
    return scene_texset_set_pair_74(&GT_LOAD_P(R1bSceneBlock, self->block)->scene, pair);
}
