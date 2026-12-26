/* GT PSP EBOOT 0x00305918 - clear byte +0x11c of the referenced cell. */
#include "r6_scene.h"

void r6_scene_cell_set_11c_zero(R6SceneCellRef *ref)
{
    GT_LOAD_P(R6SceneCell, ref->obj)->field_11c = 0;
}
