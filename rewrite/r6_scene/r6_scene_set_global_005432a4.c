/* GT PSP EBOOT 0x002f69f8 - store the global word at 0x005432a4. */
#include "r6_scene.h"

void r6_scene_set_global_005432a4(u32 value)
{
    r6_scene_global_005432a4 = value;
}
