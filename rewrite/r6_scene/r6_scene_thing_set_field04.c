/* GT PSP EBOOT 0x00304f1c - guarded store of the referenced object's word +4. */
#include "r6_scene.h"

void r6_scene_thing_set_field04(R6SceneThingRef *ref, u32 value)
{
    R6SceneThing *obj = GT_LOAD_P(R6SceneThing, ref->obj);

    if (obj->field_1a8 == 0) {
        obj->field_1a8 = 1;
        obj->field_04 = value;
        if (obj->field_1a8 == 1)
            obj->field_1a8 = 0;
    }
}
