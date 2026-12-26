/* GT PSP EBOOT 0x002f89f4 - write magic 0x73484453 and return it. */
#include "r6_scene.h"

u32 r6_scene_store_magic_7348(u32 *dst)
{
    *dst = 0x73484453u;
    return 0x73484453u;
}
