/* GT PSP EBOOT 0x0031d404 - store the 0x564b70 global. */
#include "r6_scene.h"

void r6_scene_set_global_00564b70(u32 value)
{
    r6_scene_global_00564b70 = value;
}
