/* GT PSP EBOOT 0x002f58b0 - swap the two arguments and forward to 0x43dafc. */
#include "r6_scene.h"

void r6_scene_tail_0043dafc(u32 a, u32 b)
{
    r6_scene_fn_0043dafc(b, a);
}
