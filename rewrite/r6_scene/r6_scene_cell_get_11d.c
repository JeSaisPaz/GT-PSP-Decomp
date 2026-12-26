/* GT PSP EBOOT 0x00305818 - return byte +0x11d of the referenced cell. */
#include "r6_scene.h"

u32 r6_scene_cell_get_11d(R6SceneCellRef *ref)
{
    return (u8) (GT_LOAD_P(R6SceneCell, ref->obj)->field_11d);
}
