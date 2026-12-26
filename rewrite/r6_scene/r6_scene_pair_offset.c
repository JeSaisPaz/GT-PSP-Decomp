/* GT PSP EBOOT 0x0030f038 - return the pointer to the pair at arg or the offset of the first pair. */
#include "r6_scene.h"

const u8 * r6_scene_pair_offset(const u8 *base, u32 arg)
{
    const u8 *table = r6_scene_table_0048ebc0;

    if (arg == 0) {
        u32 value;
        u32 x;
        u32 high = (u32)table[base[1]] << 8;
        u32 low = table[base[0]];
        value = low | high;
        x = (value >> 1) & 0x7ffu;
        return base + (((x << 4) - (x << 2) + 7u) >> 3);
    }
    {
        u32 shift = (arg & 1u) << 2;
        const u8 *pointer = base + ((((arg << 4) - (arg << 2)) >> 3));
        u32 high = (u32)table[pointer[1]] << 8;
        u32 low = table[pointer[0]];
        return base + (((low | high) >> shift) & 0xfffu);
    }
}
