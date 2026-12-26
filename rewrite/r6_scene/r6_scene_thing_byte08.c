/* GT PSP EBOOT 0x003049ec - read the unsigned byte at +8 of the referenced object. */
#include "r6_scene.h"

u32 r6_scene_thing_byte08(R6SceneThingRef *ref)
{
    return (u32)GT_LOAD_P(R6SceneThing, ref->obj)->field_08;
}
