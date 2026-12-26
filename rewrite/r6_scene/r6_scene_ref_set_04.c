/* GT PSP EBOOT 0x002ee858 - store value in the referenced target's +4. */
#include "r6_scene.h"

void r6_scene_ref_set_04(R6SceneRef *ref, u32 value)
{
    GT_LOAD_P(R6SceneRefTarget, ref->target)->field_04 = value;
}
