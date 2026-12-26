/* GT PSP EBOOT 0x002eeb64 - read the float at the target's +0x50. */
#include "r6_scene.h"

float r6_scene_ref_get_50(R6SceneRef *ref)
{
    return GT_LOAD_P(R6SceneRefTarget, ref->target)->field_50;
}
