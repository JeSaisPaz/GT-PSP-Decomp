/* GT PSP EBOOT 0x002d5cd4 - select an entry stride from the type selector. */
#include "r6_scene.h"

u32 r6_scene_map_stride(u32 selector, u32 value, u32 unused_a2, u32 value6)
{
    (void)unused_a2;
    switch (selector) {
    default:
        return value << 1;
    case 3:
        return value << 4;
    case 5:
    case 0x10:
    case 0x11:
        return value << 2;
    case 6:
        return value6;
    }
}
