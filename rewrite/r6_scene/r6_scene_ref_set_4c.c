/* GT PSP EBOOT 0x002ee9b8 - store the low byte at the target's +0x4c. */
#include "r6_scene.h"

void r6_scene_ref_set_4c(R6SceneRef *ref, u32 value)
{
    GT_LOAD_P(R6SceneRefTarget, ref->target)->field_4c = (u8)value;
}
