/* GT PSP EBOOT 0x00331238 - clear the 0x5654c0 globals when the argument is zero. */
#include "r6_scene.h"

void r6_scene_clear_005654c0_if_zero(u32 value)
{
    if (value == 0) {
        r6_scene_global_005654c4 = 0;
        r6_scene_global_005654c0 = 0;
    }
}
