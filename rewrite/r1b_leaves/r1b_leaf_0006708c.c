/* GT PSP EBOOT 0x0006708c - SceneTexSet word at +0x7c */
#include "r1b_leaves.h"

u32 scene_texset_field_7c(SceneTexSet *self)
{
    return GT_LOAD_P(SceneTexSetData, self->data)->field_7c;
}
