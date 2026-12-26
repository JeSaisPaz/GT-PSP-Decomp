/* GT PSP EBOOT 0x000672f4 - SceneTexSet word at +0x0c */
#include "r1b_leaves.h"

u32 scene_texset_field_0c(SceneTexSet *self)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_0c;
}
