/* GT PSP EBOOT 0x002f3cb8 - write the split selector global. */
#include "r6_scene.h"

void r6_scene_split_selector_set(u32 value)
{
    r6_scene_global_005431c0 = value;
}
