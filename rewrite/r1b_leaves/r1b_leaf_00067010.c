/* GT PSP EBOOT 0x00067010 - SceneTexSet word array at +0x48 */
#include "r1b_leaves.h"

u32 scene_texset_array_48_at(SceneTexSet *self, u32 index)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_48[index];
}
