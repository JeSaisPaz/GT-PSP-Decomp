/* GT PSP EBOOT 0x003050a8 - guarded store of halfword +0x3c when the flag is zero. */
#include "r6_scene.h"

void r6_scene_thing_set_3c(R6SceneThingRef *ref, u32 flag, s16 value)
{
    R6SceneThing *obj = GT_LOAD_P(R6SceneThing, ref->obj);

    if (flag == 0 && obj->field_1a8 == 0) {
        obj->field_1a8 = 1;
        obj->field_3c = value;
        if (obj->field_1a8 == 1)
            obj->field_1a8 = 0;
    }
}
