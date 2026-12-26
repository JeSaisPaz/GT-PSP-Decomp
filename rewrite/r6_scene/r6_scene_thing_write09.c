/* GT PSP EBOOT 0x00304eb4 - write byte +9 when the referenced state word is 0. */
#include "r6_scene.h"

void r6_scene_thing_write09(R6SceneThingRef *ref, u32 value)
{
    if (GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 0) {
        GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 1;
        GT_LOAD_P(R6SceneThing, ref->obj)->field_09 = (u8)value;
        if (GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 1)
            GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 0;
    }
}
