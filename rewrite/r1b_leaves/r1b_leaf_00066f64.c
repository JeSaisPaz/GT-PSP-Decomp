/* GT PSP EBOOT 0x00066f64 - SceneTexSet flag at +0x30 */
#include "r1b_leaves.h"

u32 scene_texset_flag_30(SceneTexSet *self)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_30;
}
