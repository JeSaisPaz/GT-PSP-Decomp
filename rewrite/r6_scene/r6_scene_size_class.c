/* GT PSP EBOOT 0x003284a4 - size-class index from the bit length of value - 1. */
#include "r6_scene.h"

u32 r6_scene_size_class(u32 unused, u32 value)
{
    u32 bits;
    u32 index;

    (void)unused;
    if (value == 0u)
        return 0;
    bits = value == 1u ? 0u : 32u - (u32)__builtin_clz(value - 1u);
    if (bits < 5u)
        return 0;
    index = bits - 5u;
    return index < 16u ? index : 15u;
}
