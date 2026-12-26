/* GT PSP EBOOT 0x000674e8 - SceneTexSet halfword array at +0x330 */
#include "r1b_leaves.h"

u32 scene_texset_field_330(SceneTexSet *self, u32 index)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_330[index];
}
