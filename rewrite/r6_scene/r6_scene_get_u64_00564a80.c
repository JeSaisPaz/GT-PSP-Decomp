/* GT PSP EBOOT 0x00318490 - return the 64-bit global at 0x564a80. */
#include "r6_scene.h"

u64 r6_scene_get_u64_00564a80(void)
{
    return ((u64)r6_scene_global_00564a84 << 32) | (u64)r6_scene_global_00564a80;
}
