/* GT PSP EBOOT 0x002f6a10 - store the global word at 0x005432a0. */
#include "r6_scene.h"

void r6_scene_set_global_005432a0(u32 value)
{
    r6_scene_global_005432a0 = value;
}
