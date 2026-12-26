/* GT PSP EBOOT 0x002d64b4 - call 0x2d6094 with the two arguments and zeros. */
#include "r6_scene.h"

s32 r6_scene_call_002d6094(u32 a, u32 b)
{
    return r6_scene_fn_002d6094(a, 0u, b, 0u);
}
