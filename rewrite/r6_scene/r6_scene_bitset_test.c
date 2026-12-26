/* GT PSP EBOOT 0x0031d410 - test a bit in the byte bitset. */
#include "r6_scene.h"

u32 r6_scene_bitset_test(R6SceneBitsetByte *self, s32 index)
{
    if (index < 0)
        return 0;
    if ((s32)self->count <= index)
        return 0;
    if ((self->bits[index >> 3] & (u8)(1u << (index & 7))) == 0)
        return 0;
    return 1;
}
