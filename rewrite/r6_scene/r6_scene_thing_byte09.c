/* GT PSP EBOOT 0x00304a58 - read the byte at +9 of the referenced object. */
#include "r6_scene.h"

u32 r6_scene_thing_byte09(R6SceneThingRef *ref)
{
    return (u32)GT_LOAD_P(R6SceneThing, ref->obj)->field_09;
}
