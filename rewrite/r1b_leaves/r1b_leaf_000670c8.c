/* GT PSP EBOOT 0x000670c8 - SceneTexSet word at +0x70 */
#include "r1b_leaves.h"

u32 scene_texset_field_70(SceneTexSet *self)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_70;
}
