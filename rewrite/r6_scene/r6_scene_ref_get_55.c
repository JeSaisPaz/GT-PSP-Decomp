/* GT PSP EBOOT 0x002eea98 - read the unsigned byte at the target's +0x55. */
#include "r6_scene.h"

u32 r6_scene_ref_get_55(R6SceneRef *ref)
{
    return (u32)GT_LOAD_P(R6SceneRefTarget, ref->target)->field_55;
}
