/* GT PSP EBOOT 0x00304d84 - write byte +8 under the state transition. */
#include "r6_scene.h"

void r6_scene_thing_write08(R6SceneThingRef *ref, u32 value)
{
    if (GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 0) {
        GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 1;
        GT_LOAD_P(R6SceneThing, ref->obj)->field_08 = (u8)value;
        if (GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 1)
            GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 0;
    }
}
