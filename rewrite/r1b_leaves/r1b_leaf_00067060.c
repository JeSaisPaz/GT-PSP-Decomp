/* GT PSP EBOOT 0x00067060 - SceneTexSet word array at +0x58 */
#include "r1b_leaves.h"

u32 scene_texset_array_58_at(SceneTexSet *self, u32 index)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_58[index];
}
