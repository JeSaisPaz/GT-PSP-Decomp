/* GT PSP EBOOT 0x002f3de8 - write the global word at 0x005431bc. */
#include "r6_scene.h"

void r6_scene_set_global_005431bc(u32 value)
{
    r6_scene_global_005431bc = value;
}
