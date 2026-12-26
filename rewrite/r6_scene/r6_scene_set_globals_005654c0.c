/* GT PSP EBOOT 0x00331220 - store the two 0x5654c0 globals and return zero. */
#include "r6_scene.h"

u32 r6_scene_set_globals_005654c0(u32 a, u32 b)
{
    r6_scene_global_005654c4 = a;
    r6_scene_global_005654c0 = b;
    return 0;
}
