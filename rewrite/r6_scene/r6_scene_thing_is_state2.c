/* GT PSP EBOOT 0x00304898 - true when the referenced state word is 2. */
#include "r6_scene.h"

u32 r6_scene_thing_is_state2(R6SceneThingRef *ref)
{
    return GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 2u;
}
