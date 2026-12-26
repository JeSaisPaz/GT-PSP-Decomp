/* GT PSP EBOOT 0x0032d950 - write one through the pointer and return one. */
#include "r6_scene.h"

u32 r6_scene_set_d950_bit(u32 unused, u8 *out)
{
    (void)unused;
    *out = 1;
    return 1;
}
