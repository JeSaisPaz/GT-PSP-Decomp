/* GT PSP EBOOT 0x002ee6c0 - store a float in the referenced target's +0x50. */
#include "r6_scene.h"

void r6_scene_ref_set_float50(R6SceneRef *ref, float value)
{
    GT_LOAD_P(R6SceneRefTarget, ref->target)->field_50 = value;
}
