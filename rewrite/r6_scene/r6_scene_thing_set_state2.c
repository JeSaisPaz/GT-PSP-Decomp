/* GT PSP EBOOT 0x003049dc - set the referenced state word to 2. */
#include "r6_scene.h"

void r6_scene_thing_set_state2(R6SceneThingRef *ref)
{
    GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 2u;
}
