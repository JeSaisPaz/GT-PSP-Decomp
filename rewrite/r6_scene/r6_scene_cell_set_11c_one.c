/* GT PSP EBOOT 0x00305908 - set byte +0x11c of the referenced cell to one. */
#include "r6_scene.h"

void r6_scene_cell_set_11c_one(R6SceneCellRef *ref)
{
    GT_LOAD_P(R6SceneCell, ref->obj)->field_11c = 1;
}
