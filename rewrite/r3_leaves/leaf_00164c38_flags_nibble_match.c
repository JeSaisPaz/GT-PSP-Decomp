/* GT PSP EBOOT 0x00164c38 - nibble test on flags +0xE0 (bit 14 gate). */
#include "r3_leaves.h"

u32 leaf_00164c38_flags_nibble_match(R3SceneNode *self)
{
    u32 x = self->flags_e0;
    u32 result = 0u;
    if ((x & 0x4000u) != 0u) {
        u32 mid = (x >> 4) & 0xFu;
        u32 high = (x >> 8) & 0xFu;
        result = (((mid ^ x) & high) == 0u) ? 1u : 0u;
        if ((x & 0xF00u) == 0u) {
            result = 1u;
            if ((x & 0xF0u) != 0u)
                result = ((x & mid) != 0u) ? 1u : 0u;
        }
    }
    return result;
}
