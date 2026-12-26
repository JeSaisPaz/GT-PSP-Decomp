/* GT PSP EBOOT 0x003049f8 - true when the referenced object word +0 is 1. */
#include "r6_scene.h"

u32 r6_scene_thing_is_state1(R6SceneThingRef *ref)
{
    return GT_LOAD_P(R6SceneThing, ref->obj)->field_00 == 1u;
}
