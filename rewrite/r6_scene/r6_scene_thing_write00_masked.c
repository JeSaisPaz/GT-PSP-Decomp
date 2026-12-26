/* GT PSP EBOOT 0x00305040 - guarded store of the low byte of value into word +0. */
#include "r6_scene.h"

void r6_scene_thing_write00_masked(R6SceneThingRef *ref, u32 value)
{
    R6SceneThing *obj = GT_LOAD_P(R6SceneThing, ref->obj);

    if (obj->field_1a8 == 0) {
        obj->field_1a8 = 1;
        obj->field_00 = value & 0xffu;
        if (obj->field_1a8 == 1)
            obj->field_1a8 = 0;
    }
}
