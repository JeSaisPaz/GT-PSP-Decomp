/* GT PSP EBOOT 0x00304a0c - return the signed halfword at +0x3c, or -1 when nonzero. */
#include "r6_scene.h"

s32 r6_scene_thing_metric(R6SceneThingRef *ref, u32 nonzero)
{
    if (nonzero != 0)
        return -1;
    return (s32)GT_LOAD_P(R6SceneThing, ref->obj)->field_3c;
}
