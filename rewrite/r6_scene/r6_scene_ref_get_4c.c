/* GT PSP EBOOT 0x002ee9c4 - read the unsigned byte at the target's +0x4c. */
#include "r6_scene.h"

u32 r6_scene_ref_get_4c(R6SceneRef *ref)
{
    return (u32)GT_LOAD_P(R6SceneRefTarget, ref->target)->field_4c;
}
