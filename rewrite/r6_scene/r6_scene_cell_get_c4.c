/* GT PSP EBOOT 0x003059a4 - return one of the four indexed words, or one out of range. */
#include "r6_scene.h"

u32 r6_scene_cell_get_c4(R6SceneCellRef *ref, u32 index)
{
    if (index < 4u)
        return GT_LOAD_P(R6SceneCell, ref->obj)->field_c4[index];
    return 1;
}
