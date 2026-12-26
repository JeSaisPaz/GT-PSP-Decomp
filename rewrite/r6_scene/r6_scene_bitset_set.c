/* GT PSP EBOOT 0x0031d758 - set or clear a bit in the byte bitset. */
#include "r6_scene.h"

void r6_scene_bitset_set(R6SceneBitsetByte *self, s32 index, u32 set)
{
    if (index >= 0 && index < (s32)self->count) {
        u8 bit = (u8)(1u << (index & 7));
        u8 value = self->bits[index >> 3];
        if ((u8)set != 0)
            value |= bit;
        else
            value &= (u8)~bit;
        self->bits[index >> 3] = value;
    }
}
