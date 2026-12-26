/* GT PSP EBOOT 0x00066f70 - SceneTexSet word array at +0x10 */
#include "r1b_leaves.h"

u32 scene_texset_array_10_at(SceneTexSet *self, u32 index)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_10[index];
}
