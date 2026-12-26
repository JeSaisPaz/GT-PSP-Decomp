/* GT PSP EBOOT 0x00067038 - SceneTexSet word array at +0x50 */
#include "r1b_leaves.h"

u32 scene_texset_array_50_at(SceneTexSet *self, u32 index)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_50[index];
}
