/* GT PSP EBOOT 0x0032d990 - test whether the 0x565168 global equals two. */
#include "r6_scene.h"

u32 r6_scene_global_00565168_is_two(void)
{
    return r6_scene_global_00565168 == 2;
}
