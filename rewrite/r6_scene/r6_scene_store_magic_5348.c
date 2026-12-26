/* GT PSP EBOOT 0x002f8a04 - write magic 0x53484453 and return it. */
#include "r6_scene.h"

u32 r6_scene_store_magic_5348(u32 *dst)
{
    *dst = 0x53484453u;
    return 0x53484453u;
}
