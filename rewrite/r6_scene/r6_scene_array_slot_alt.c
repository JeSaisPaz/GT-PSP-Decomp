/* GT PSP EBOOT 0x002ffbb4 - array base plus index * 0xf0. */
#include "r6_scene.h"

u32 r6_scene_array_slot_alt(const R6SceneArrayRef *ref, u32 index)
{
    return GT_LOAD_P(R6SceneArrayTarget, ref->target)->base + index * 0xf0u;
}
