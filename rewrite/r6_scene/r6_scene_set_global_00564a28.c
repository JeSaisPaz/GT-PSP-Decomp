/* GT PSP EBOOT 0x003168bc - store the 0x564a28 global. */
#include "r6_scene.h"

void r6_scene_set_global_00564a28(u32 value)
{
    r6_scene_global_00564a28 = value;
}
