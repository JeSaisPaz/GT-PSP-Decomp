/* GT PSP EBOOT 0x00304a70 - read the signed byte at +0x39 of the referenced object. */
#include "r6_scene.h"

s32 r6_scene_thing_byte39(R6SceneThingRef *ref)
{
    return (s32)GT_LOAD_P(R6SceneThing, ref->obj)->field_39;
}
