/* GT PSP EBOOT 0x0032d9a4 - test whether the 0x565168 global equals one. */
#include "r6_scene.h"

u32 r6_scene_global_00565168_is_one(void)
{
    return r6_scene_global_00565168 == 1;
}
