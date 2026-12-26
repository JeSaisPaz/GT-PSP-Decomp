/* GT PSP EBOOT 0x00067120 - SceneTexSet flag at +0x154 */
#include "r1b_leaves.h"

u32 scene_texset_flag_154(SceneTexSet *self)
{
    u32 result = GT_LOAD_P(SceneTexSetData, self->data)->field_154 != 0u;
    r1b_leave_v1(GT_LOAD_P(SceneTexSetData, self->data));
    return result;
}
