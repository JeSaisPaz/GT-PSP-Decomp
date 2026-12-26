/* GT PSP EBOOT 0x003052fc - store the 0x543450 global. */
#include "r6_scene.h"

void r6_scene_set_global_00543450(u32 value)
{
    r6_scene_global_00543450 = value;
}
