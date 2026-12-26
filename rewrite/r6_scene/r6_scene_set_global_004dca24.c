/* GT PSP EBOOT 0x003053c8 - store the 0x4dca24 global. */
#include "r6_scene.h"

void r6_scene_set_global_004dca24(u32 unused, u32 value)
{
    (void)unused;
    r6_scene_global_004dca24 = value;
}
