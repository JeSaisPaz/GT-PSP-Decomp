/* GT PSP EBOOT 0x002d8988 - look up a play name through 0x2d88dc with length 14. */
#include "r6_scene.h"

u32 r6_scene_playname_lookup(u32 a, u32 b)
{
    return r6_scene_fn_002d88dc(a, b, 0x0eu, r6_scene_str_0048cf1c);
}
