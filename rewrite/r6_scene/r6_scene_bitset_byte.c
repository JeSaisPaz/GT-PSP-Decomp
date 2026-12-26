/* GT PSP EBOOT 0x0031d458 - return a byte of the bitset, or zero out of range. */
#include "r6_scene.h"

u32 r6_scene_bitset_byte(R6SceneBitsetByte *self, s32 index)
{
    if (index >= 0 && index < (((s32)self->count + 7) >> 3))
        return (u8) (self->bits[index]);
    return (u8) (0);
}
