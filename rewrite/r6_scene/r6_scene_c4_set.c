/* GT PSP EBOOT 0x002ffa2c - store the low byte at the referenced target's +0xc4. */
#include "r6_scene.h"

void r6_scene_c4_set(R6SceneC4Ref *ref, u32 value)
{
    GT_LOAD_P(R6SceneC4Target, ref->target)->field_c4 = (u8)value;
}
