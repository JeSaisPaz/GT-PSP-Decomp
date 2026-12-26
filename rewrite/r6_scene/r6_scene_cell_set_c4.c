/* GT PSP EBOOT 0x0030597c - store one of the four indexed words, defaulting zero to one. */
#include "r6_scene.h"

void r6_scene_cell_set_c4(R6SceneCellRef *ref, u32 index, u32 value)
{
    if (value == 0)
        value = 1;
    if (index < 4u)
        GT_LOAD_P(R6SceneCell, ref->obj)->field_c4[index] = value;
}
