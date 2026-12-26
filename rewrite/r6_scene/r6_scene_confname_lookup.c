/* GT PSP EBOOT 0x002d89ac - look up a conf name through 0x2d88dc with length 0x40. */
#include "r6_scene.h"

void r6_scene_confname_lookup(u32 a, u32 b)
{
    (void)r6_scene_fn_002d88dc(a, b, 0x40u, r6_scene_str_0048cf28);
}
