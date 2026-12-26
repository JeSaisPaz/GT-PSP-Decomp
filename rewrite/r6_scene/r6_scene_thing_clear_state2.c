/* GT PSP EBOOT 0x00304d54 - clear the state word when it is 2. */
#include "r6_scene.h"

void r6_scene_thing_clear_state2(R6SceneThingRef *ref)
{
    if (GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 == 2u)
        GT_LOAD_P(R6SceneThing, ref->obj)->field_1a8 = 0;
}
