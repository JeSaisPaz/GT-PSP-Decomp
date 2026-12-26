/* GT PSP EBOOT 0x000670a4 - SceneTexSet word at +0x6c */
#include "r1b_leaves.h"

u32 scene_texset_field_6c(SceneTexSet *self)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_6c;
}
