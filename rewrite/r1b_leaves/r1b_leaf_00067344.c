/* GT PSP EBOOT 0x00067344 - SceneTexSet pair at +0x74 */
#include "r1b_leaves.h"

u32 scene_texset_set_pair_74(SceneTexSet *self, const R1bPair8 *pair)
{
    u32 second = pair->second;
    GT_LOAD_P(SceneTexSetData, self->data)->field_78 = second;
    GT_LOAD_P(SceneTexSetData, self->data)->field_74 = pair->first;
    return second;
}
